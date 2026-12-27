#include <stddef.h>
#include <stdio.h>
#include "azb_dynamic_array.h"

void print(int* x) {
    for (size_t i = 0; i < azb_darray_get_length(x); i++) {
        printf("%d ", x[i]);
    }
    printf("\n%ld, %ld\n\n", azb_darray_get_capacity(x), azb_darray_get_length(x));
}

int main() {
    int* x = NULL;
    x = azb_darray_alloc(sizeof(int), 2, 5);
    x[0] = 1;
    x[1] = 3;
    print(x);

    azb_darray_grow(x);
    print(x);
    azb_darray_resize_to(x, 15);
    for (size_t i = 0; i < azb_darray_get_capacity(x); i++) {
        printf("%d ", x[i]);
    }
    printf("\n%ld, %ld\n\n", azb_darray_get_capacity(x), azb_darray_get_length(x));

    azb_darray_push(x, 5);
    print(x);
    printf("%d\n", azb_darray_pop(x));
    print(x);

    azb_darray_push(x, 20);
    print(x);
    printf("%d\n", azb_darray_del_swap(x, 0));
    print(x);

    azb_darray_push(x, 50);
    azb_darray_del_at(x, 0);
    print(x);

    azb_darray_unordered_insert_at(x, 5, 0);
    print(x);

    azb_darray_insert_at(x, 7, 0);
    print(x);

    azb_darray_clear(x);
    for (int i = 0; i < 10; i++) {
        azb_darray_push(x, i);
    }
    print(x);
    // _azb_darray_shift_left(azb_darray_get_header(x), sizeof(*x), 5, 1);
    azb_darray_del_at(x, 4);
    print(x);

    azb_darray_clear(x);
    for (int i = 0; i < 10; i++) {
        azb_darray_push(x, i);
    }
    // _azb_darray_shift_left(azb_darray_get_header(x), sizeof(*x), 5, 4);
    azb_darray_del_from(x, 1, 4);
    print(x);

    azb_darray_clear(x);
    for (int i = 0; i < 10; i++) {
        azb_darray_push(x, i);
    }
    // _azb_darray_shift_left(azb_darray_get_header(x), sizeof(*x), 10, 1);
    azb_darray_del_at(x, 9);
    print(x);

    azb_darray_clear(x);
    for (int i = 0; i < 10; i++) {
        azb_darray_push(x, i);
    }
    // _azb_darray_shift_left(azb_darray_get_header(x), sizeof(*x), 11, 1);
    azb_darray_del_at(x, 10);
    print(x);

    azb_darray_clear(x);
    for (int i = 0; i < 10; i++) {
        azb_darray_push(x, i);
    }
    // _azb_darray_shift_left(azb_darray_get_header(x), sizeof(*x), 9, 4);
    azb_darray_del_from(x, 5, 4);
    print(x);

    azb_darray_clear(x);
    for (int i = 0; i < 10; i++) {
        azb_darray_push(x, i);
    }
    // _azb_darray_shift_left(azb_darray_get_header(x), sizeof(*x), 9, 3);
    azb_darray_del_from(x, 6, 3);
    print(x);

    azb_darray_clear(x);
    for (int i = 0; i < 10; i++) {
        azb_darray_push(x, i);
    }
    // _azb_darray_shift_left(azb_darray_get_header(x), sizeof(*x), 9, 3);
    azb_darray_del_from(x, 6, 5);
    print(x);

    azb_darray_clear(x);
    for (size_t i = 0; i < azb_darray_get_capacity(x); i++) {
        x[i] = 0;
    }
    for (int i = 0; i < 10; i++) {
        azb_darray_push(x, i);
    }
    _azb_darray_shift_right(azb_darray_get_header(x), sizeof(*x), 9, 5);
    print(x);


    azb_darray_dealloc(x);
}
