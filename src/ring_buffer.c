// SPDX-License-Identifier: BSD-3-Clause

#include "ring_buffer.h"
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>

int ring_buffer_init(so_ring_buffer_t *ring, size_t cap)
{
	/* TODO: implement ring_buffer_init */
	// (void) ring;
	// (void) cap;

	// ring = malloc(sizeof(so_ring_buffer_t));

	if (ring == NULL) {
		return -1;
	}

	ring->cap = cap;
	ring->data = malloc(cap);

	if (ring->data == NULL) {
		return -1;
	}

	printf("%ld\n", ring->cap);
	// fflush(stdin);

	ring->write_pos = 0;
	ring->read_pos = 0;

	printf("%ld %ld %ld\n", ring->write_pos, ring->read_pos, ring->cap);

	pthread_mutex_init(&ring->lock, NULL);
	pthread_mutex_lock(&ring->lock);


	return 1;
}

ssize_t ring_buffer_enqueue(so_ring_buffer_t *ring, void *data, size_t size)
{
	/* TODO: implement ring_buffer_enqueue */
	// (void) ring;
	// (void) data;
	// (void) size;

	if (ring->read_pos == (ring->write_pos + size) % ring->cap) {
		return 0;
	}
	
	memcpy(ring->data + ring->write_pos, data, size);
	
	ring->write_pos += size;
	ring->write_pos = ring->write_pos % ring->cap;


	return size;
}

ssize_t ring_buffer_dequeue(so_ring_buffer_t *ring, void *data, size_t size)
{
	/* TODO: Implement ring_buffer_dequeue */
	// (void) ring;
	// (void) data;
	// (void) size;

	if (ring->read_pos == ring->write_pos) {
		return 0;
	}

	memcpy(data, ring->data + ring->read_pos, size);

	ring->read_pos += size;
	ring->read_pos = ring->read_pos % ring->cap;

	return size;
}

void ring_buffer_destroy(so_ring_buffer_t *ring)
{
	/* TODO: Implement ring_buffer_destroy */
	// (void) ring;
	
	free(ring->data);
	free(ring);
	ring = NULL;
}

void ring_buffer_stop(so_ring_buffer_t *ring)
{
	/* TODO: Implement ring_buffer_stop */
	// (void) ring;

	// pthread_mutex_lock(&ring->lock);
	pthread_mutex_unlock(&ring->lock);
}
