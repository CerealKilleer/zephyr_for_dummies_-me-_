// SPDX-License-Identifier: GPL-3.0-or-later //

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <queue.h>
#include <zephyr/kernel.h>
#include <shared_resources.h>
#include <humidity_sensor.h>

void humidity_sensor_task(void)
{
	while (1) {
		uint32_t hum = 40 + rand() % 20;

		k_mutex_lock(&hum_mutex, K_FOREVER);
		enqueue(&hum_queue, hum);
		k_condvar_signal(&hum_cv);
		k_mutex_unlock(&hum_mutex);

		k_mutex_lock(&printf_mutex, K_FOREVER);
		printf("[Humidity Sensor] Produced: %u %%\n", hum);
		k_mutex_unlock(&printf_mutex);

		k_msleep(700);
	}
}
