#pragma once

#include <stdio.h>
#include <pthread.h>

#define CAPACITY 1000

// Get the index of the parent
#define GO_UP(x) (((x) - 1) >> 1)

// Get the index of the left child
#define GO_LEFT(x) (((x) << 1) + 1)

// Get the index of the right child
#define GO_RIGHT(x) (((x) << 1) + 2)

typedef struct {
	void *arr;
	int size;
	int capacity;
	size_t data_size;
	int (*cmp)(const void *key1, const void *key2);
} heap_t;

// Function that returns the top element
void *heap_top(heap_t *heap);

// Function that initialize a min heap
heap_t *heap_init(size_t data_size, int (*func)(const void *, const void *));

// Function that returns if it is empty
int heap_empty(heap_t *heap);

// Functiont that reorders the heap for pop function
void heap_pop_fix(heap_t *heap, int pos);

// Function that insert data in the heap
void heap_insert(heap_t *heap, void *data);

// Function that fixex the inserrion of the heap
void push_up(heap_t *heap, int pos);

// Function that deletes the first element
void heap_pop(heap_t *heap);

// Function that frees the heap
void free_heap(heap_t *heap);
