// SPDX-License-Identifier: GPL-3.0-or-later //

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <queue.h>
#include <zephyr/kernel.h>
#include <shared_resources.h>

void data_logger_task(void)
{
	while (true) {
		uint32_t temp = -1;
		uint32_t hum = -1;

		{
			k_mutex_lock(&temp_mutex, K_FOREVER);
			k_condvar_wait(&temp_cv, &temp_mutex, K_FOREVER);
			dequeue(&temp_queue, &temp);
			k_mutex_unlock(&temp_mutex);

		}

		{
			k_mutex_lock(&hum_mutex, K_FOREVER);
			k_condvar_wait(&hum_cv, &hum_mutex, K_FOREVER);
			dequeue(&hum_queue, &hum);
			k_mutex_unlock(&hum_mutex);
		}

		k_mutex_lock(&printf_mutex, K_FOREVER);
		printf("[Data Logger] Logged: Temp= %u °C, Hum= %u %%\n", temp, hum);
		k_mutex_unlock(&printf_mutex);

		k_msleep(300);
	}
}
