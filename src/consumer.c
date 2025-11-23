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
	so_consumer_ctx_t *ctx = (so_consumer_ctx_t *)arg;

	so_ring_buffer_t *ring = ctx->producer_rb;
	heap_t *heap = ctx->heap;
	so_packet_t *data = malloc(PKT_SZ);

	if (!data) {
		perror("ALLOC ERROR");
		exit(-1);
	}

	while (1) {
		int res = ring_buffer_dequeue(ring, data, PKT_SZ);

		if (res) {
			process_packet_t packet;
			so_hdr_t header = data->hdr;

			packet.valid = process_packet(data);
			packet.hash = packet_hash(data);
			packet.timestamp = header.timestamp;


			pthread_mutex_lock(&ctx->output_lock);
			heap_insert(heap, &packet);


			if (heap->size > 200)
				pthread_cond_signal(&ctx->print);

			pthread_mutex_unlock(&ctx->output_lock);

		} else {
			break;
		}
	}

	free(data);

	pthread_mutex_lock(&ctx->output_lock);

	ctx->consumers--;

	if (ctx->consumers == 0) {
		ctx->done = 1;
		ring_buffer_destroy(ring);
		pthread_cond_signal(&ctx->print);
	}

	pthread_mutex_unlock(&ctx->output_lock);

	return NULL;
}

void *consumer_print(void *arg)
{
	so_consumer_ctx_t *ctx = (so_consumer_ctx_t *)arg;
	heap_t *heap = ctx->heap;
	process_packet_t *data = malloc(sizeof(process_packet_t));

	char *aux;

	while (1) {
		pthread_mutex_lock(&ctx->output_lock);

		while (heap->size < 50 && !ctx->done)
			pthread_cond_wait(&ctx->print, &ctx->output_lock);

		if (heap_empty(heap) && ctx->done) {
			pthread_mutex_unlock(&ctx->output_lock);
			break;
		}

		aux = heap_top(heap);
		memcpy(data, aux, sizeof(process_packet_t));
		heap_pop(heap);

		if (heap->size == 200)
			pthread_cond_broadcast(&ctx->write);

		pthread_mutex_unlock(&ctx->output_lock);

		if (data->valid == 1) {
			fprintf(ctx->out, "PASS %016lx %d\n", data->hash, data->timestamp);
			fflush(ctx->out);
		} else {
			fprintf(ctx->out, "DROP %016lx %d\n", data->hash, data->timestamp);
			fflush(ctx->out);
		}
	}

	// Free all the memory used
	pthread_cond_destroy(&ctx->print);
	pthread_cond_destroy(&ctx->write);
	pthread_mutex_destroy(&ctx->output_lock);
	free_heap(heap);
	fclose(ctx->out);
	free(arg);
	free(data);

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
	arg->consumers = num_consumers;
	arg->done = 0;
	pthread_mutex_init(&arg->output_lock, NULL);
	pthread_cond_init(&arg->print, NULL);
	pthread_cond_init(&arg->write, NULL);

	arg->heap = heap_init(sizeof(process_packet_t), cmp_function);

	for (int i = 0; i < num_consumers; i++) {
		pthread_create(&pid, NULL, consumer_thread, arg);
		tids[i] = pid;
	}

	pthread_create(&pid, NULL, consumer_print, arg);
	tids[num_consumers] = pid;

	return num_consumers + 1;
}
