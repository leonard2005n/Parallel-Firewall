// SPDX-License-Identifier: BSD-3-Clause

#include <pthread.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

#include "consumer.h"
#include "ring_buffer.h"
#include "packet.h"
#include "utils.h"

void *consumer_thread(void *arg)
{
	/* TODO: implement consumer thread */
	// (void) ctx;
	so_consumer_ctx_t *ctx = (so_consumer_ctx_t *)arg;

	so_ring_buffer_t *ring = ctx->producer_rb;

	// fprintf(ctx->out, "wow");


	// pthread_mutex_lock(&ring->lock);
	
	// while(ring_buffer_dequeue(ring, *data, PKT_SZ))

	so_packet_t *data = malloc(PKT_SZ);
	while(ring_buffer_dequeue(ring, data, PKT_SZ) == 0) {

	}

	// ring_buffer_dequeue(ring, data, PKT_SZ);

	

	do {
	if (process_packet(data)) {
		so_hdr_t header = data->hdr;
		fprintf(ctx->out, "PASS %016lx %lu", packet_hash(data), header.timestamp);
	}
	} while(ring_buffer_dequeue(ring, data, PKT_SZ) == 0);

	// pthread_mutex_unlock(&ring->lock);

	return 0;
}

int create_consumers(pthread_t *tids,
					 int num_consumers,
					 struct so_ring_buffer_t *rb,
					 const char *out_filename)
{
	// (void) tids;
	// (void) num_consumers;
	// (void) rb;
	// (void) out_filename;

	pthread_t pid;
	so_consumer_ctx_t *arg = malloc(sizeof(so_consumer_ctx_t));
	arg->out = fopen(out_filename, "wt");
	arg->producer_rb = rb;
	// void *(*thread_function)(void *) = (void *(*)(void *))consumer_thread;

	for (int i = 0; i < num_consumers; i++) {
		/*
		 * TODO: Launch consumer threads
		 **/
		
		pthread_create(&tids[i], NULL, consumer_thread, arg);
		// tids[i] = pid;
	}

	return num_consumers;
}
