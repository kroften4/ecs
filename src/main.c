#include <stdio.h>
#include "dense_arr.h"

int main()
{
	struct dense_arr *arr = darr_init(10, sizeof(int));
	int a = 5;
	darr_add_inside(arr, &a, 5);
	int b = *(int *)darr_get_ptr(arr, 5);
	printf("b: %d\n", b);
	return 0;
}
