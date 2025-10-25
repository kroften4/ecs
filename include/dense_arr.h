#ifndef __DENSE_ARR_H__
#define __DENSE_ARR_H__

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define INVALID_INDEX (size_t)-1

struct dense_arr {
	uint8_t *dense;
	size_t *dense_to_sparce;
	size_t item_size;
	size_t size_dense;
	size_t *sparce;
	size_t size_sparce;
};

/*
 * get pointer to an item by the dense array index
 */
void *dense_get_ptr(struct dense_arr *arr, int dense_idx)
{
	return arr->dense + arr->item_size * dense_idx;
}

/*
 * add an item to the back of the dense array
 */
void dense_add(struct dense_arr *arr, void *new_item)
{
	uint8_t *p = dense_get_ptr(arr, arr->size_dense++);
	memcpy(p, new_item, arr->item_size);
}

// void dense_remove(struct dense_arr *arr, size_t idx)
// {
// 	uint8_t *p = dense_get_ptr(arr, arr->size++);
// }

/*
 * get pointer to an item by the sparce array index (redirecting to the dense
 * array)
 */
void *get_ptr(struct dense_arr *arr, int sparce_idx)
{
	size_t dense_idx = arr->sparce[sparce_idx];
	return dense_get_ptr(arr, dense_idx);
}

/*
 * add an item, place it's index at the back of sparce array
 */
void add_back(struct dense_arr *arr, void *new_item)
{
	size_t sparce_idx = arr->size_sparce++;
	arr->dense_to_sparce[arr->size_dense++] = sparce_idx;
	arr->sparce[sparce_idx] = arr->size_dense;
	dense_add(arr, new_item);
}

/*
 * add an item, place it's index at the specified place in sparce array
 */
void add_inside(struct dense_arr *arr, void *new_item, size_t idx)
{
	assert(idx < arr->size_sparce &&
	       "Inserting past the sparce array size");
	arr->dense_to_sparce[arr->size_dense++] = idx;
	arr->sparce[idx] = arr->size_dense;
	dense_add(arr, new_item);
}

/*
 * mark `idx` as invalid index in sparce array, replace dense target item with
 * dense last item
 */
void remove(struct dense_arr *arr, size_t idx)
{
	size_t dense_idx = arr->sparce[idx];
	size_t last_dense_idx = arr->size_dense - 1;

	arr->dense_to_sparce[dense_idx] = arr->dense_to_sparce[last_dense_idx];

	uint8_t *item = dense_get_ptr(arr, dense_idx);
	uint8_t *last = dense_get_ptr(arr, last_dense_idx);
	memcpy(item, last, arr->item_size);

	arr->size_dense--;
	arr->sparce[idx] = INVALID_INDEX;
}

#endif // __DENSE_ARR_H__
