// SPDX-License-Identifier: BSD-3-Clause

#include "ring_buffer.h"
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>

int ring_buffer_init(so_ring_buffer_t *ring, size_t cap)
{
	if (!ring) {
		perror("ALLOC ERROR");
		return -1;
	}

	ring->cap = cap;
	ring->data = malloc(cap);

	if (!ring->data) {
		perror("ALLOC ERROR");
		exit(-1);
	}

	ring->write_pos = 0;
	ring->read_pos = 0;
	ring->no_stop = 1;

	// Mutex
	pthread_mutex_init(&ring->lock, NULL);

	// Cond init
	pthread_cond_init(&ring->full, NULL);
	pthread_cond_init(&ring->empty, NULL);

	return 1;
}

ssize_t ring_buffer_enqueue(so_ring_buffer_t *ring, void *data, size_t size)
{
	pthread_mutex_lock(&ring->lock);

	while (ring->read_pos == (ring->write_pos + size) % ring->cap && ring->no_stop) {
		pthread_cond_broadcast(&ring->full);
		pthread_cond_wait(&ring->empty, &ring->lock);
	}

	if (ring->no_stop == 0 && ring->read_pos == (ring->write_pos + size) % ring->cap) {
		pthread_mutex_unlock(&ring->lock);
		return 0;
	}

	memcpy(ring->data + ring->write_pos, data, size);

	ring->write_pos += size;
	ring->write_pos = ring->write_pos % ring->cap;


	pthread_cond_signal(&ring->full);
	pthread_mutex_unlock(&ring->lock);

	return size;
}

ssize_t ring_buffer_dequeue(so_ring_buffer_t *ring, void *data, size_t size)
{
	pthread_mutex_lock(&ring->lock);

	while (ring->read_pos == ring->write_pos && ring->no_stop) {
		pthread_cond_signal(&ring->empty);
		pthread_cond_wait(&ring->full, &ring->lock);
	}

	if (ring->no_stop == 0 && ring->read_pos == ring->write_pos) {
		pthread_mutex_unlock(&ring->lock);
		return 0;
	}

	if (ring->read_pos == ring->write_pos) {
		pthread_mutex_unlock(&ring->lock);
		return 0;
	}

	memcpy(data, ring->data + ring->read_pos, size);

	ring->read_pos += size;
	ring->read_pos = ring->read_pos % ring->cap;

	pthread_cond_signal(&ring->empty);
	pthread_mutex_unlock(&ring->lock);

	return size;
}

void ring_buffer_destroy(so_ring_buffer_t *ring)
{
	free(ring->data);
	pthread_mutex_destroy(&ring->lock);
	pthread_cond_destroy(&ring->full);
	pthread_cond_destroy(&ring->empty);
}

void ring_buffer_stop(so_ring_buffer_t *ring)
{
	pthread_mutex_lock(&ring->lock);

	ring->no_stop = 0;
	pthread_cond_broadcast(&ring->full);
	pthread_cond_broadcast(&ring->empty);

	pthread_mutex_unlock(&ring->lock);
}
