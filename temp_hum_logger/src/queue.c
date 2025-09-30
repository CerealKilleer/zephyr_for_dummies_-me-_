// SPDX-License-Identifier: GPL-3.0-or-later //

#include <stdint.h>
#include <zephyr/kernel.h>
#include <queue.h>

bool enqueue(struct queue *queue, uint32_t data)
{
	if (queue->size == QUEUE_MAX_SIZE) {
		return false;
	}

	uint8_t rear_idx = queue->rear;

	queue->data[rear_idx] = data;
	queue->rear = (rear_idx + 1) % QUEUE_MAX_SIZE;
	queue->size += 1;

	return true;
}

bool dequeue(struct queue *queue, uint32_t *data)
{
	if (queue->size == 0) {
		return false;
	}

	uint8_t front_idx = queue->front;

	*data = queue->data[front_idx];
	queue->front = (front_idx + 1) % QUEUE_MAX_SIZE;
	queue->size -= 1;

	return true;
}
