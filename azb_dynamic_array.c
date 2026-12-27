#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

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
    return darray_header + 1;
}

void _azb_darray_shift_left(azb_darray_header* header, int element_size, size_t index, int num_elements) {
    if ((int)index - num_elements < 0)
        return;

    if (index < header->length) {
        char* darray = (char*)(header + 1);
        memmove(darray + ((index - num_elements) * element_size), darray + (index * element_size), element_size * (header->length - index));
        header->length -= num_elements;
    }
    else {
        if (index - num_elements <= header->length)
            header->length = index - num_elements;
    }
}

// not safe
void _azb_darray_shift_right(azb_darray_header* header, int element_size, size_t index, int num_elements) {
    if (header->length + num_elements > header->capacity)
        return;

    char* darray = (char*)(header + 1);
    memmove(darray + ((index + num_elements) * element_size), darray + (index * element_size), element_size * (header->length - index));
    header->length += num_elements;
}
