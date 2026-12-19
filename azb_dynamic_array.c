#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

#include "azb_dynamic_array.h"

void* _azb_darray_alloc(size_t element_size, int num_elements, int capacity) {
    azb_darray_header* header = malloc(element_size * capacity + sizeof(azb_darray_header));
    if (header == NULL)
        return NULL;

    header->length = num_elements;
    header->capacity = capacity;

    return header + 1;
}

void* _azb_darray_resize(azb_darray_header* darray_header, int element_size, int new_capacity) {
    if (darray_header == NULL)
        return NULL;

    azb_darray_header* tmp =  realloc(darray_header, element_size * new_capacity + sizeof(azb_darray_header));
    if (tmp == NULL)
        return darray_header + 1;

    darray_header = tmp;
    darray_header->capacity = new_capacity;
    return tmp + 1;
}

void _azb_darray_del(azb_darray_header* header, int index, int element_size, int num_elements) {
    char* darray = (char*)(header + 1);
    memmove(darray + (index * element_size), darray + ((index + num_elements) * element_size), element_size * (header->length - index - num_elements));
    header->length -= num_elements;
}

void _azb_darray_insert_shift(azb_darray_header* header, int element_size, int index) {
    char* darray = (char*)(header + 1);
    memmove(darray + ((index + 1) * element_size), darray + ((index) * element_size), element_size * (header->length - index));
    header->length += 1;
}
