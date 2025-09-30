// SPDX-License-Identifier: GPL-3.0-or-later //

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <queue.h>
#include <zephyr/kernel.h>
#include <shared_resources.h>

void temperature_sensor_task(void)
{
	while (1) {
		uint32_t temp = 20 + rand() % 10;

		k_mutex_lock(&temp_mutex, K_FOREVER);
		enqueue(&temp_queue, temp);
		k_condvar_signal(&temp_cv);
		k_mutex_unlock(&temp_mutex);

		k_mutex_lock(&printf_mutex, K_FOREVER);
		printf("[Temp Sensor] Produced: %u °C\n", temp);
		k_mutex_unlock(&printf_mutex);

		k_msleep(500);
	}
}
