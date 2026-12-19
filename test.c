#include <stdio.h>
#include <stdlib.h>
#include "azb_dynamic_array.h"

int main() {
    int* x = NULL;
    printf("%d\n", azb_darray_should_grow(x, 1));
    azb_darray_grow(x);
    azb_darray_resize_to(x, 10);
    azb_darray_push(x, 1);
    x = azb_darray_alloc(sizeof(int), 2, 5);
    x[0] = 1;
    x[1] = 3;
    printf("%d, %d\n", x[0], x[1]);
    printf("%ld, %ld\n\n", azb_darray_get_capacity(x), azb_darray_get_length(x));
    azb_darray_grow(x);
    printf("%ld, %ld\n\n", azb_darray_get_capacity(x), azb_darray_get_length(x));
    azb_darray_resize_to(x, 15);
    printf("%ld, %ld\n\n", azb_darray_get_capacity(x), azb_darray_get_length(x));
    azb_darray_push(x, 5);
    printf("%d, %d, %d\n", x[0], x[1], x[2]);
    printf("%ld, %ld\n\n", azb_darray_get_capacity(x), azb_darray_get_length(x));
    printf("%d\n", azb_darray_pop(x));
    printf("%d, %d\n", x[0], x[1]);
    printf("%ld, %ld\n\n", azb_darray_get_capacity(x), azb_darray_get_length(x));
    azb_darray_push(x, 20);
    printf("%d, %d\n", x[0], x[1]);
    printf("%d\n", azb_darray_del_swap(x, 0));
    printf("%d, %d\n", x[0], x[1]);
    printf("%ld, %ld\n\n", azb_darray_get_capacity(x), azb_darray_get_length(x));
    azb_darray_push(x, 50);
    printf("here:\n%d, %d, %d\n", x[0], x[1], x[2]);
    azb_darray_del_at(x, 0);
    printf("%d, %d\n", x[0], x[1]);
    printf("%ld, %ld\n\n", azb_darray_get_capacity(x), azb_darray_get_length(x));
    azb_darray_unordered_insert_at(x, 5, 0);
    printf("%d, %d, %d\n", x[0], x[1], x[2]);
    printf("%ld, %ld\n\n", azb_darray_get_capacity(x), azb_darray_get_length(x));
    azb_darray_insert_at(x, 7, 0);
    printf("%d, %d, %d, %d\n", x[0], x[1], x[2], x[3]);
    printf("%ld, %ld\n\n", azb_darray_get_capacity(x), azb_darray_get_length(x));
    azb_darray_dealloc(x);
}
