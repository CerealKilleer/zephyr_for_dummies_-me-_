// Asi mismo se debe llamar el .yaml
#define DT_DRV_COMPAT mpu6050_driver

#include <errno.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/kernel.h>

#include "mpu6050.h"
LOG_MODULE_REGISTER(mpu6050);

// Dirección para lectura de datos
#define MPU6050_REG_ACCEL_XOUT_H 0x3B // Primer byte de aceleración X
#define MPU6050_REG_ACCEL_XOUT_L 0x3C
#define MPU6050_REG_ACCEL_YOUT_H 0x3D
#define MPU6050_REG_ACCEL_YOUT_L 0x3E
#define MPU6050_REG_ACCEL_ZOUT_H 0x3F
#define MPU6050_REG_ACCEL_ZOUT_L 0x40

#define MPU6050_REG_TEMP_OUT_H 0x41 // Temperatura
#define MPU6050_REG_TEMP_OUT_L 0x42

#define MPU6050_REG_GYRO_XOUT_H 0x43 // Giroscopio
#define MPU6050_REG_GYRO_XOUT_L 0x44
#define MPU6050_REG_GYRO_YOUT_H 0x45
#define MPU6050_REG_GYRO_YOUT_L 0x46
#define MPU6050_REG_GYRO_ZOUT_H 0x47
#define MPU6050_REG_GYRO_ZOUT_L 0x48

// Registros de configuración
#define MPU6050_REG_PWR_MGMT_1 0x6B   // Control de potencia
#define MPU6050_REG_ACCEL_CONFIG 0x1C // Configuración acelerómetro
#define MPU6050_REG_GYRO_CONFIG 0x1B  // Configuración giroscopio
#define MPU6050_REG_WHOAMI 0x75       // Identificación del chip

// Valor esperado para WHOAMI
#define MPU6050_WHOAMI_VALUE 0x68

static int mpu6050_init(const struct device *dev);
static int mpu6050_read_accel(const struct device *dev, struct mpu6050_accel *accel);
static int mpu6050_read_gyro(const struct device *dev, struct mpu6050_gyro *gyro);
static int mpu6050_read_temp(const struct device *dev, int16_t *temp);
static int mpu6050_read_all(const struct device *dev, struct mpu6050_data *data);

// funciones privadas

/**
 * @brief Escribir un valor en un registro del MPU6050 via I2C
 *
 * @param dev Dispositivo (para acceder a i2c_bus)
 * @param reg Dirección del registro que se escribirá
 * @param value Valos a escribir
 *
 * @return 0 si tiene exito, ret si falla
 */
static int mpu6050_write_register(const struct device *dev, uint8_t reg, uint8_t value)
{
    const struct mpu6050_config *cfg = dev->config;
    uint8_t buf[2] = {reg, value};

    int ret = i2c_write_dt(&cfg->i2c_bus, buf, sizeof(buf));

    if (ret < 0)
    {
        LOG_ERR("Error escribiendo registro 0x%02X: %d", reg, ret);
        return ret;
    }

    return 0;
}

/**
 * @brief Leer un dato de un registro del MPU
 *
 * @param dev Dispositivo
 * @param reg Dirección del registro que se leerá
 * @param value Puntero donde se guardara el valor leido
 *
 * @return 0 si tiene exito, ret si falla
 *
 */
static int mpu6050_read_register(const struct device *dev, uint8_t reg, uint8_t *value)
{
    const struct mpu6050_config *cfg = dev->config;

    // en i2c, primero se escribe en el registro que se va leer y luego se lee jajaja
    int ret = i2c_write_dt(&cfg->i2c_bus, &reg, 1);

    if (ret < 0)
    {
        LOG_ERR("Error especificando registro 0x%02X: %d", reg, ret);
        return ret;
    }

    // ahora si leemos xd
    ret = i2c_read_dt(&cfg->i2c_bus, value, 1);
    if (ret < 0)
    {
        LOG_ERR("Error leyendo registro 0x%02X: %d", reg, ret);
        return ret;
    }

    return 0;
}

/**
 * @brief Leer 2 bytes del MPU6050 (HIGH Y LOW) y convinarlos
 *
 * @param dev Dispositivo
 * @param reg_high Dirección del byte alto
 * @param value Puntero donde se guarda el valor de 16 bits
 *
 * @return 0 si tiene éxito, ret si falla
 */
static int mpu6050_read_word(const struct device *dev, uint8_t reg_high, int16_t *value)
{
    const struct mpu6050_config *cfg = dev->config;
    uint8_t buf[2];

    // en i2c, primero se escribe en el registro que se va leer, esta vez se leen 2
    int ret = i2c_write_read_dt(&cfg->i2c_bus, &reg_high, 1, buf, 2);

    if (ret < 0)
    {
        LOG_ERR("Error Leyendo el registro 0x%02X: %d", reg_high, ret);
        return ret;
    }

    // combinar el valor
    *value = ((int16_t)buf[0] << 8) | buf[1];

    return 0;
}

/**
 * @brief Lee solo la aceleración
 *
 * @param dev Device del i2c
 * @param accel Puntero a la estructura donde se almacena los valores de aceleración
 *
 * @return 0 si todo sale bien, ret si falla
 */
static int mpu6050_read_accel(const struct device *dev, struct mpu6050_accel *accel)
{
    int ret;

    ret = mpu6050_read_word(dev, MPU6050_REG_ACCEL_XOUT_H, &accel->x);
    if (ret < 0)
    {

        LOG_ERR("Error Leyendo el registro 0x%02X: %d", MPU6050_REG_ACCEL_XOUT_H, ret);
        return ret;
    }

    ret = mpu6050_read_word(dev, MPU6050_REG_ACCEL_YOUT_H, &accel->y);
    if (ret < 0)
    {

        LOG_ERR("Error Leyendo el registro 0x%02X: %d", MPU6050_REG_ACCEL_YOUT_H, ret);
        return ret;
    }

    ret = mpu6050_read_word(dev, MPU6050_REG_ACCEL_ZOUT_H, &accel->z);
    if (ret < 0)
    {

        LOG_ERR("Error Leyendo el registro 0x%02X: %d", MPU6050_REG_ACCEL_ZOUT_H, ret);
        return ret;
    }

    return 0;
}

/**
 * @brief Lee solo la aceleración
 *
 * @param dev Device del i2c
 * @param gyro Puntero a la estructura donde se almacena los valores del giroscopio
 *
 * @return 0 si todo sale bien, ret si falla
 */
static int mpu6050_read_gyro(const struct device *dev, struct mpu6050_gyro *gyro)
{
    int ret;

    ret = mpu6050_read_word(dev, MPU6050_REG_GYRO_XOUT_H, &gyro->x);
    if (ret < 0)
    {

        LOG_ERR("Error Leyendo el registro 0x%02X: %d", MPU6050_REG_GYRO_XOUT_H, ret);
        return ret;
    }

    ret = mpu6050_read_word(dev, MPU6050_REG_GYRO_YOUT_H, &gyro->y);
    if (ret < 0)
    {

        LOG_ERR("Error Leyendo el registro 0x%02X: %d", MPU6050_REG_GYRO_YOUT_H, ret);
        return ret;
    }

    ret = mpu6050_read_word(dev, MPU6050_REG_GYRO_ZOUT_H, &gyro->z);
    if (ret < 0)
    {

        LOG_ERR("Error Leyendo el registro 0x%02X: %d", MPU6050_REG_GYRO_ZOUT_H, ret);
        return ret;
    }

    return 0;
}

static int mpu6050_read_temp(const struct device *dev, int16_t *temp)
{
    int ret = mpu6050_read_word(dev, MPU6050_REG_TEMP_OUT_H, temp);

    if (ret < 0)
        return ret;

    LOG_DBG("Temperatura: %d (raw)", *temp);

    return 0;
}

static int mpu6050_read_all(const struct device *dev, struct mpu6050_data *data)
{
    int ret;

    // Simplemente llamamos a las funciones individuales
    // (En una versión optimizada, leerías todo de una sola lectura I2C)

    ret = mpu6050_read_accel(dev, &data->accel);
    if (ret < 0)
        return ret;

    ret = mpu6050_read_gyro(dev, &data->gyro);
    if (ret < 0)
        return ret;

    ret = mpu6050_read_temp(dev, &data->temp);
    if (ret < 0)
        return ret;

    data->timestamp = k_uptime_get(); // Guardar marca de tiempo

    return 0;
}

// funcion de inicialización

/**
 * @brief Inicializa el sensor
 *
 * Se llama automaticamente en el boot por Zephyr
 * - valida que el i2c este disponible
 * - verifica que el sensor responde mediante el registro whoami
 * - Configura los registros del sensor
 * - Activa el sensor
 */
static int mpu6050_init(const struct device *dev)
{

    const struct mpu6050_config *cfg = dev->config;
    uint8_t whoami;
    int ret;

    LOG_INF("Inicializando MPU6050...");

    // validar si el i2c esta listo
    if (!i2c_is_ready_dt(&cfg->i2c_bus))
    {
        LOG_ERR("Bus i2c no esta listo");
        return -ENODEV;
    }

    LOG_DBG("Bus i2c listo");

    // verificar que el sensor responde
    ret = mpu6050_read_register(dev, MPU6050_REG_WHOAMI, &whoami);
    if (ret < 0)
    {
        LOG_ERR("Error al leer el whoami");
        return ret;
    }

    if (whoami != MPU6050_WHOAMI_VALUE)
    {
        LOG_ERR("WhoAmI incorrecto: 0x%02X (esperado 0x%02X)", whoami, MPU6050_WHOAMI_VALUE);
        return ret;
    }

    LOG_INF("Sensor encontrado: WHOAMI = 0x%02X\r\n", whoami);

    // encender el sensor
    ret = mpu6050_write_register(dev, MPU6050_REG_PWR_MGMT_1, 0x00);

    if (ret < 0)
    {
        LOG_ERR("Error despertando el sensor");
        return ret;
    }

    k_msleep(10); // Esperar a que se despierte
    LOG_DBG("Sensor despierto");

    // configurar el sensor
    uint8_t accel_range_bits = 0x00; // ±2g por defecto
    switch (cfg->range_accel)
    {
    case 4:
        accel_range_bits = 0x08;
        break; // ±4g
    case 8:
        accel_range_bits = 0x10;
        break; // ±8g
    case 16:
        accel_range_bits = 0x18;
        break; // ±16g
    default:
        accel_range_bits = 0x00; // ±2g
    }

    ret = mpu6050_write_register(dev, MPU6050_REG_ACCEL_CONFIG, accel_range_bits);
    if (ret < 0)
    {
        LOG_ERR("Error configurando acelerómetro");
        return ret;
    }

    LOG_DBG("Acelerómetro configurado: ±%dg", cfg->range_accel);

    // ========== PASO 5: Configurar rango giroscopio ==========
    // Bits 4-3 seleccionan el rango:
    // 00 = ±250 deg/s
    // 01 = ±500 deg/s
    // 10 = ±1000 deg/s
    // 11 = ±2000 deg/s

    uint8_t gyro_range_bits = 0x00; // ±250 deg/s por defecto
    switch (cfg->range_gyro)
    {
    case 500:
        gyro_range_bits = 0x08;
        break; // ±500
    case 1000:
        gyro_range_bits = 0x10;
        break; // ±1000
    case 2000:
        gyro_range_bits = 0x18;
        break; // ±2000
    default:
        gyro_range_bits = 0x00; // ±250
    }

    ret = mpu6050_write_register(dev, MPU6050_REG_GYRO_CONFIG, gyro_range_bits);
    if (ret < 0)
    {
        LOG_ERR("Error configurando giroscopio");
        return ret;
    }

    LOG_DBG("Giroscopio configurado: ±%d deg/s", cfg->range_gyro);

    LOG_INF("MPU6050 inicializado exitosamente");
    return 0;
}

// Registrar la API (los macro magic tricks)


/**
 * @brief Instancia de la API
 * 
 * Vinculamos las funciones privadas con la estructura de API
 * Esto es lo que tu aplicación verá
 */
static const struct mpu6050_api mpu6050_api_funcs = {
    .read_accel = mpu6050_read_accel,
    .read_gyro = mpu6050_read_gyro,
    .read_temp = mpu6050_read_temp,
    .read_all = mpu6050_read_all,
};


/**
 * @brief Macro que genera codigo para cada instancia del MPU6050
 * 
 * Para cada nodo en el devicetree con compatible = "mpu6050_driver"
 * esta macro crea: 
 *      - Una configuración (extraida del .dts)
 *      - Un dispositivo registrado en zephyr
 *      - Se llama a mpu6050_init de manera automatica
 */
#define MPU6050_DEFINE(inst)                                                                \
                                                                                            \
        /* Crear la configuración para esta instacncia, llenando los datos del .dts*/       \
        static const struct mpu6050_config mpu6050_config_##inst = {                        \
            .i2c_bus = I2C_DT_SPEC_GET(DT_INST(inst, mpu6050_driver)),                      \
            .range_accel =  DT_INST_PROP(inst, range_accel),                                \
            .range_gyro = DT_INST_PROP(inst, range_gyro),                                   \
        };                                                                                  \
                                                                                            \
        /* Registrar el dispositivo en Zephyr*/                                             \
        DEVICE_DT_INST_DEFINE(inst,                                                         \
                              mpu6050_init,                                                 \
                              NULL,                                                         \
                              NULL,                                                         \
                              &mpu6050_config_##inst,                                       \
                              POST_KERNEL,                                                  \
                              51,                                 \
                              &mpu6050_api_funcs);

// Esta macro se llama automáticamente por Zephyr
// Busca en el .dts todos los nodos con status = "okay" y compatible = "mpu6050,driver"
// Para cada uno, llama a MPU6050_DEFINE(0), MPU6050_DEFINE(1), etc.
DT_INST_FOREACH_STATUS_OKAY(MPU6050_DEFINE)
