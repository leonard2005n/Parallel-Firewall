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

	// pthread_mutex_lock(&ring->lock);
	while (1) {
		so_packet_t *data = malloc(PKT_SZ);

		if (!data) {
			perror("ALLOC ERROR");
			exit(-1);
		}

		int res = ring_buffer_dequeue(ring, data, PKT_SZ);

		if (res) {
			int valid = process_packet(data);
			unsigned long hash = packet_hash(data);
			so_hdr_t header = data->hdr;

			pthread_mutex_lock(&ctx->output_lock);

			if (valid) {
				fprintf(ctx->out, "PASS %016lx %lu\n", hash, header.timestamp);
				printf("PASS %016lx %lu\n", hash, header.timestamp);
			} else {
				fprintf(ctx->out, "DROP %016lx %lu\n", hash, header.timestamp);
				printf("DROP %016lx %lu\n", hash, header.timestamp);
			}

			pthread_mutex_unlock(&ctx->output_lock);

		} else {
			printf("SUGI PULA\n");
			break;
		}

		free(data);
	}

	return NULL;
}

int create_consumers(pthread_t *tids,
					 int num_consumers,
					 struct so_ring_buffer_t *rb,
					 const char *out_filename)
{

	so_consumer_ctx_t *arg = malloc(sizeof(so_consumer_ctx_t));

	if (!arg) {
		perror("ALLOC ERROR");
		exit(-1);
	}

	pthread_t pid;

	arg->out = fopen(out_filename, "wt");
	arg->producer_rb = rb;
	pthread_mutex_init(&arg->output_lock, NULL);

	for (int i = 0; i < num_consumers; i++) {
		pthread_create(&pid, NULL, consumer_thread, arg);
		tids[i] = pid;
	}

	return num_consumers;
}
