/**
 * Sparse-Dense array pool
 *
 * Exposes `struct dense_arr` and related functions.
 *
 * The thought behind using this instead of a regular array for entity
 * components storage is that we can save on empty space if a component is not
 * used by most entities. (I SHOULD LOOK INTO OTHER DATA STRUCTURES/ARCHETYPES +
 * BULK OPERATIONS) (i should have probably used regular arrays first and then
 * do some profiling and figure something out)
 */

#ifndef __DENSE_ARR_H__
#define __DENSE_ARR_H__

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/**
 * Invalid `sparce` array elements are marked with this
 */
#define DARR_INVALID_INDEX (size_t)-1

/**
 * `dense` array stores actual items of `item_size`
 *
 * `dense_to_sparse` is a redirect array from dense to sparce indices. Required
 * for fast removal operations.
 *
 * `dense_to_sparse` and `dense` arrays are of equal size and capacity (in
 * number of elements) and are extended if needed on insertion.
 *
 * `sparce` array contains dense array indices and acts as a redirect to the
 * dense array elements.
 */
struct dense_arr {
	uint8_t *dense;
	size_t *dense_to_sparce;
	size_t item_size;
	size_t size_dense;
	size_t capacity_dense;
	size_t *sparce;
	size_t size_sparce;
};

/**
 * Allocate and initialize new struct and it's components. Dense arrays are
 * allocated 1 block initially
 */
struct dense_arr *darr_init(size_t capacity, size_t item_size);

/**
 * get pointer to an item by the dense array index
 */
void *__darr_dense_get_ptr(struct dense_arr *arr, int dense_idx);

/**
 * get pointer to an item by the sparce array index (redirecting to the dense
 * array)
 */
void *darr_get_ptr(struct dense_arr *arr, int sparce_idx);

/**
 * add an item, place it's index at the specified place in sparce array
 */
void darr_add_inside(struct dense_arr *arr, void *new_item, size_t idx);

/**
 * mark `idx` as invalid index in sparce array, replace dense target item with
 * dense last item
 */
void darr_remove(struct dense_arr *arr, size_t idx);

#endif // __DENSE_ARR_H__
