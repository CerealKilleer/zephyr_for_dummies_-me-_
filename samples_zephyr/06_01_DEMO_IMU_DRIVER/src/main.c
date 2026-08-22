#include <stdio.h>
#include <stdbool.h>
#include <zephyr/kernel.h>

#include "mpu6050.h"

static const int32_t sleep_time_ms = 100;
static const struct device *imu = DEVICE_DT_GET(DT_ALIAS(my_imu));

int main(void) 
{
    int ret;
    struct mpu6050_data data;

    if (!device_is_ready(imu)) {
        printk("ERROR: IMU is not ready \r\n");
        return 0;
    }

    // Get the APU from the device
    const struct mpu6050_api *mpu_api = (const struct mpu6050_api *)imu->api;


    while(true) 
    {
        ret = mpu_api->read_all(imu, &data);

        if (ret < 0) {
            printk("Error (%d): Failed to read IMU data\r\n", ret);
            k_msleep(sleep_time_ms);
            continue;
        }

        // Conversión a unidades físicas (rango por defecto: +-2g, +-250 dps)
        int32_t ax_mg = (int32_t)data.accel.x * 1000 / 16384;
        int32_t ay_mg = (int32_t)data.accel.y * 1000 / 16384;
        int32_t az_mg = (int32_t)data.accel.z * 1000 / 16384;

        int32_t gx_mdps = (int32_t)data.gyro.x * 1000 / 131;
        int32_t gy_mdps = (int32_t)data.gyro.y * 1000 / 131;
        int32_t gz_mdps = (int32_t)data.gyro.z * 1000 / 131;

        int32_t temp_cC = (int32_t)data.temp * 100 / 340 + 3653;

        printk("accel[mg]=(%d %d %d) gyro[mdps]=(%d %d %d) temp[cC]=%d\r\n",
               ax_mg, ay_mg, az_mg,
               gx_mdps, gy_mdps, gz_mdps,
               temp_cC);

        k_msleep(sleep_time_ms);

    }

    return 0;
}