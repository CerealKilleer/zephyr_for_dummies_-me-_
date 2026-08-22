#ifndef ZEPHYR_DRIVER_SENSOR_MPU6050_H_
#define ZEPHYR_DRIVER_SENSOR_MPU6050_H_

#include <zephyr/types.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>



/**
 * @brief Estructura para almacenar datos del acelerometro (3 ejes)
 * 
 * El MPU6050 mide aceleracion en X, Y, Z
 * Los valores estan en raw
 */
struct mpu6050_accel
{
    int16_t x;
    int16_t y;
    int16_t z;
};

/**
 * @brief Estructura para almacenar datos del giroscopio (3 ejes)
 */
struct mpu6050_gyro
{
    int16_t x;
    int16_t y;
    int16_t z;
};

/**
 * @brief Estructura para almacenar datos completos de la IMU
 */
struct mpu6050_data
{
    struct mpu6050_accel accel;
    struct mpu6050_gyro gyro;
    int16_t temp;
    int32_t timestamp;
};

/**
 * @brief API del driver
 */
struct mpu6050_api
{
    

    /**
     * @brief Lee la aceleracion del sensor
     * 
     * @param dev Dispositivo del MPU6050
     * @param accel Puntero a estructura donde se guarda la aceleración
     * @return 0 si tiene exito, codigo de error si falla
     */
    int (*read_accel)(const struct device *dev, struct mpu6050_accel *accel);
    
    /**
     * @brief Lee la aceleración angular del sensor
     * 
     * @param dev Dispositivo del MPU6050
     * @param gyro Puntero a estructura donde se guarda el giroscopio
     * @return 0 si tiene exito, codigo de error si falla
     */
    int (*read_gyro)(const struct device *dev, struct mpu6050_gyro *gyro);
    

    /**
     * @brief Lee la temperatura del sensor
     * 
     * @param dev Dispositivo del MPU6050
     * @param temp Puntero a estructura a la variable de temperatura
     * @return 0 si tiene exito, codigo de error si falla
     */
    int (*read_temp)(const struct device *dev, int16_t *temp);

    /**
     * @brief Lee todos los datos del sensor
     * 
     * @param dev Dispositivo del MPU6050
     * @param data Puntero a estructura donde se guardan todos los datos
     * @return 0 si tiene exito, codigo de error si falla
     */
    int (*read_all)(const struct device *dev, struct mpu6050_data *data);

};


/**
 * @brief Configuración del MPU6050
 * 
 * Estructura que se rellena automaticamente del DT
 */
struct mpu6050_config
{
    struct i2c_dt_spec i2c_bus;
    uint8_t range_accel;
    uint8_t range_gyro;
};

/**
 * @brief Datos en tiempo de ejecución
 * 
 * Los datos que pueden cambiar durante el tiempo de ejecución.
 */
struct mpu6050_data_runtime
{
    struct mpu6050_accel accel_last;
    struct mpu6050_gyro gyro_last;
    int16_t temp_last;
};

#endif // ZEPHYR_DRIVER_SENSOR_MPU6050_H_
