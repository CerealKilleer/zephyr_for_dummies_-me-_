/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef __QUEUE_H__
#define __QUEUE_H__
	#include <stdint.h>
	#include <stdbool.h>
	#define QUEUE_MAX_SIZE 10
	struct queue {
		uint32_t data[QUEUE_MAX_SIZE];
		uint8_t size;
		uint8_t front;
		uint8_t rear;
	};

	bool enqueue(struct queue *queue, uint32_t data);
	bool dequeue(struct queue *queue, uint32_t *data);
#endif
