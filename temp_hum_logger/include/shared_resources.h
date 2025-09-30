/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef __SHARED_RESOURCES_H__
#define __SHARED_RESOURCES_H__
#include <queue.h>

extern struct queue temp_queue;
extern struct queue hum_queue;
extern struct k_mutex temp_mutex;
extern struct k_mutex hum_mutex;
extern struct k_mutex printf_mutex;
extern struct k_condvar temp_cv;
extern struct k_condvar hum_cv;

#endif
