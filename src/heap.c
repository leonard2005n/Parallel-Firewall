// SPDX-License-Identifier: BSD-3-Clause

#include "heap.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>

// Function that initialize a min heap
heap_t *heap_init(size_t data_size, int (*func)(const void *, const void *))
{
	heap_t *heap = malloc(sizeof(heap_t));

	if (!heap) {
		perror("heap malloc err");
		exit(1);
	}

	heap->data_size = data_size;
	heap->capacity = CAPACITY;
	heap->size = 0;
	heap->arr = malloc(data_size * heap->capacity);
	heap->cmp = func;

	if (!heap->arr) {
		perror("heap arr malloc err");
		exit(1);
	}

	return heap;
}

// Function that returns the top element
void *heap_top(heap_t *heap)
{
	return heap->arr;
}

// Function that returns if it is empty
int heap_empty(heap_t *heap)
{
	return heap->size <= 0;
}

// Functiont that reorders the heap for pop function
void heap_pop_fix(heap_t *heap, int pos)
{
	char *arr = heap->arr;
	int l, r, min, p = pos;
	int changed;
	void *aux = malloc(heap->data_size);

	if (!aux) {
		perror("AUX MALLOC ERROR");
		exit(1);
	}

	do {
		changed = 0;
		min = p;
		l = GO_LEFT(p);
		r = GO_RIGHT(p);

		if (p >= heap->size) {
			free(aux);
			return;
		}

		if (l < heap->size) {
			if (heap->cmp(arr + min * heap->data_size, arr + l * heap->data_size) > 0)
				min = l;
		}

		if (r < heap->size) {
			if (heap->cmp(arr + min * heap->data_size, arr + r * heap->data_size) > 0)
				min = r;
		}

		if (min != p) {
			changed = 1;

			memcpy(aux, arr + p * heap->data_size, heap->data_size);
			memcpy(arr + p * heap->data_size, arr + min * heap->data_size, heap->data_size);
			memcpy(arr + heap->data_size * min, aux, heap->data_size);
		}

		p = min;
	} while (changed);

	free(aux);
}

// Function that deletes the first element
void heap_pop(heap_t *heap)
{
	if (heap_empty(heap))
		return;

	char *arr = heap->arr;

	// Copy the last elemt to the first position
	memcpy(arr, arr + (heap->size - 1) * heap->data_size, heap->data_size);
	heap->size--;
	heap_pop_fix(heap, 0);
}

// Function that insert data in the heap
void heap_insert(heap_t *heap, void *data)
{
	char *arr = heap->arr;

	memcpy(arr + heap->size * heap->data_size, data, heap->data_size);
	push_up(heap, heap->size);

	heap->size++;

	if (heap->size == heap->capacity) {
		heap->capacity *= 2;

		heap->arr = realloc(heap->arr, heap->capacity * heap->data_size);
	}
}

// Function that fixex the inserrion of the heap
void push_up(heap_t *heap, int pos)
{
	char *arr = heap->arr;
	int parent;
	void *aux = malloc(heap->data_size);
	int changed;

	if (!aux) {
		perror("AUX ERROR");
		exit(1);
	}

	do {
		changed = 0;
		parent = GO_UP(pos);

		if (pos == 0) {
			free(aux);
			return;
		}


		if (heap->cmp(arr + pos * heap->data_size, arr + parent * heap->data_size) < 0) {
			changed = 1;

			memcpy(aux, arr + pos * heap->data_size, heap->data_size);
			memcpy(arr + pos * heap->data_size, arr + parent * heap->data_size, heap->data_size);
			memcpy(arr + parent * heap->data_size, aux, heap->data_size);
		}

		pos = parent;
	} while (changed);

	free(aux);
}

void free_heap(heap_t *heap)
{
	free(heap->arr);
	free(heap);
}
