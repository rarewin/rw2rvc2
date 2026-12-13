#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rw2rvc2.h"

static int tracking_enabled = 0;
static size_t malloc_call_count = 0;
static size_t last_malloc_size = 0;
static size_t realloc_call_count = 0;
static size_t last_realloc_size = 0;

/**
 * @brief malloc 呼び出し回数と確保サイズを記録するラッパー
 */
static void *test_malloc(size_t size)
{
	if (tracking_enabled) {
		malloc_call_count++;
		last_malloc_size = size;
	}
	return malloc(size);
}

/**
 * @brief realloc 呼び出し回数と確保サイズを記録するラッパー
 */
static void *test_realloc(void *ptr, size_t size)
{
	if (tracking_enabled) {
		realloc_call_count++;
		last_realloc_size = size;
	}
	return realloc(ptr, size);
}

#define malloc test_malloc
#define realloc test_realloc
#include "../src/util.c"
#undef malloc
#undef realloc

static int check_size(const char *label, size_t actual, size_t expected)
{
	if (actual != expected) {
		fprintf(stderr, "FAIL [%s]: got %zu bytes, expected %zu bytes\n", label, actual, expected);
		return 1;
	}
	return 0;
}

static int check_elements(const struct vector_t *v, size_t count)
{
	size_t i;

	for (i = 0; i < count; i++) {
		void *expected = (void *)(uintptr_t)(i + 1);
		if (v->data[i] != expected) {
			fprintf(stderr, "FAIL [element %zu]: got %p, expected %p\n", i, v->data[i], expected);
			return 1;
		}
	}
	return 0;
}

int main(void)
{
	int failures = 0;
	size_t i;
	struct vector_t *v = new_vector();

	tracking_enabled = 1;

	/* 初期容量内 (0..15): 確保は発生しない */
	for (i = 0; i < VECTOR_DATA_DEFAULT_CAPACITY; i++) {
		vector_push(v, (void *)(uintptr_t)(i + 1));
	}
	failures += check_size("initial len", v->len, 16);
	failures += check_size("initial capacity", v->capacity, 16);
	failures += check_size("initial malloc count", malloc_call_count, 0);
	failures += check_size("initial realloc count", realloc_call_count, 0);

	/* 初回拡張 (17 個目, capacity 16 -> 32, malloc) */
	vector_push(v, (void *)(uintptr_t)17);
	failures += check_size("1st expand len", v->len, 17);
	failures += check_size("1st expand capacity", v->capacity, 32);
	failures += check_size("1st expand malloc count", malloc_call_count, 1);
	failures += check_size("1st expand realloc count", realloc_call_count, 0);
	failures += check_size("1st expand malloc size", last_malloc_size, sizeof(void *) * 32);
	failures += check_elements(v, 17);

	/* 2 回目拡張 (18..33 個目, capacity 32 -> 64, realloc) */
	for (i = 17; i < 32; i++) {
		vector_push(v, (void *)(uintptr_t)(i + 1));
	}
	failures += check_size("before 2nd expand malloc count", malloc_call_count, 1);
	failures += check_size("before 2nd expand realloc count", realloc_call_count, 0);

	vector_push(v, (void *)(uintptr_t)33);
	failures += check_size("2nd expand len", v->len, 33);
	failures += check_size("2nd expand capacity", v->capacity, 64);
	failures += check_size("2nd expand malloc count", malloc_call_count, 1);
	failures += check_size("2nd expand realloc count", realloc_call_count, 1);
	failures += check_size("2nd expand realloc size", last_realloc_size, sizeof(void *) * 64);
	failures += check_elements(v, 33);

	/* 3 回目拡張 (34..65 個目, capacity 64 -> 128, realloc) */
	for (i = 33; i < 64; i++) {
		vector_push(v, (void *)(uintptr_t)(i + 1));
	}
	failures += check_size("before 3rd expand malloc count", malloc_call_count, 1);
	failures += check_size("before 3rd expand realloc count", realloc_call_count, 1);

	vector_push(v, (void *)(uintptr_t)65);
	failures += check_size("3rd expand len", v->len, 65);
	failures += check_size("3rd expand capacity", v->capacity, 128);
	failures += check_size("3rd expand malloc count", malloc_call_count, 1);
	failures += check_size("3rd expand realloc count", realloc_call_count, 2);
	failures += check_size("3rd expand realloc size", last_realloc_size, sizeof(void *) * 128);
	failures += check_elements(v, 65);

	tracking_enabled = 0;
	free(v->data);
	v->data = NULL;

	if (failures == 0) {
		printf("PASS: vector_push allocation sizes match expected capacity\n");
		return 0;
	}

	fprintf(stderr, "TOTAL FAILURES: %d\n", failures);
	return 1;
}
