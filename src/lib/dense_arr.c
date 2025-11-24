#include "dense_arr.h"

/**
 * Allocate and initialize new struct and it's components. Dense arrays are
 * allocated 1 block initially
 */
struct dense_arr *darr_init(size_t capacity, size_t item_size)
{
	struct dense_arr *arr = malloc(sizeof(struct dense_arr));

	arr->sparce = malloc(sizeof(size_t) * capacity);
	arr->size_sparce = capacity;

	arr->dense = malloc(item_size);
	arr->dense_to_sparce = malloc(sizeof(size_t));
	arr->size_dense = 0;
	arr->capacity_dense = 1;
	arr->item_size = item_size;
	return arr;
}

/**
 * reallocate `dense` and `dense_to_sparce` to double their capacities
 */
void __darr_dense_expand(struct dense_arr *arr)
{
	arr->dense = realloc(arr->dense, arr->capacity_dense * 2);
	arr->dense_to_sparce =
		realloc(arr->dense_to_sparce, arr->capacity_dense * 2);
	arr->capacity_dense *= 2;
}

/**
 * get pointer to an item by the dense array index
 */
void *__darr_dense_get_ptr(struct dense_arr *arr, int dense_idx)
{
	return arr->dense + arr->item_size * dense_idx;
}

/**
 * add an item to the back of the dense array
 */
void __darr_dense_add(struct dense_arr *arr, void *new_item)
{
	if (arr->size_dense == arr->capacity_dense) {
		__darr_dense_expand(arr);
	}
	uint8_t *p = (uint8_t *)__darr_dense_get_ptr(arr, arr->size_dense++);
	memcpy(p, new_item, arr->item_size);
}

/**
 * get pointer to an item by the sparce array index (redirecting to the dense
 * array)
 */
void *darr_get_ptr(struct dense_arr *arr, int sparce_idx)
{
	size_t dense_idx = arr->sparce[sparce_idx];
	return __darr_dense_get_ptr(arr, dense_idx);
}

// /**
//  * add an item, place it's index at the back of sparce array
//  *
//  * results in an overflow because the size of sparce array is static and
//  * equal to it's capacity
//  */
// void darr_add_back(struct dense_arr *arr, void *new_item)
// {
// 	size_t dense_last_idx = arr->size_dense;
// 	darr_dense_add(arr, new_item);
// 	size_t sparce_idx = arr->size_sparce++;
// 	arr->dense_to_sparce[dense_last_idx] = sparce_idx;
// 	arr->sparce[sparce_idx] = arr->size_dense;
// }

/**
 * add an item, place it's index at the specified place in sparce array
 */
void darr_add_inside(struct dense_arr *arr, void *new_item, size_t idx)
{
	assert(idx < arr->size_sparce &&
	       "Inserting past the sparce array size");
	// call this first because it expands the dense array if necessary
	// (i should probably do the `dense_to_sparse` inserting there too)
	__darr_dense_add(arr, new_item);
	arr->dense_to_sparce[arr->size_dense - 1] = idx;
	arr->sparce[idx] = arr->size_dense - 1;
}

/**
 * mark `idx` as invalid index in sparce array, replace dense target item with
 * dense last item
 */
void darr_remove(struct dense_arr *arr, size_t idx)
{
	size_t dense_idx = arr->sparce[idx];
	size_t last_dense_idx = arr->size_dense - 1;

	arr->dense_to_sparce[dense_idx] = arr->dense_to_sparce[last_dense_idx];

	uint8_t *item = (uint8_t *)__darr_dense_get_ptr(arr, dense_idx);
	uint8_t *last = (uint8_t *)__darr_dense_get_ptr(arr, last_dense_idx);
	memcpy(item, last, arr->item_size);

	arr->size_dense--;
	arr->sparce[idx] = DARR_INVALID_INDEX;
}
