// SPDX-License-Identifier: GPL-3.0-or-later //

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/uart.h>
#include <temp_sensor.h>
#include <humidity_sensor.h>
#include <queue.h>
#include <data_logger.h>

struct queue temp_queue;
struct queue hum_queue;

K_MUTEX_DEFINE(temp_mutex);
K_MUTEX_DEFINE(hum_mutex);
K_MUTEX_DEFINE(printf_mutex);
K_CONDVAR_DEFINE(temp_cv);
K_CONDVAR_DEFINE(hum_cv);

BUILD_ASSERT(DT_NODE_HAS_COMPAT(DT_CHOSEN(zephyr_console), zephyr_cdc_acm_uart),
	     "Console device is not ACM CDC UART device");

K_THREAD_DEFINE(temp_th_id, 4000, temperature_sensor_task, NULL, NULL, NULL, 5, 0, 0);
K_THREAD_DEFINE(hum_th_id, 4000, humidity_sensor_task, NULL, NULL, NULL, 5, 0, 0);
K_THREAD_DEFINE(data_logger_th_id, 4000, data_logger_task, NULL, NULL, NULL, 5, 0, 0);
