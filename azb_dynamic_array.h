/* 
 * This project is inspired and influenced by Sean Barrett's stb_ds https://github.com/nothings/stb/blob/master/stb_ds.h
 */
#ifndef AZB_DYNAMIC_ARRAY_H
#define AZB_DYNAMIC_ARRAY_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>


#define AZB_DARRAY_DEFAULT_CAPACITY 20
#define AZB_DARRAY_DEFAULT_CAPACITY_SCALE 2

typedef struct {
    size_t length;
    size_t capacity;
} azb_darray_header;

#define azb_darray_get_length(a) ( azb_darray_get_header((a))->length )
#define azb_darray_get_capacity(a) ( azb_darray_get_header((a))->capacity )
#define azb_darray_get_header(a) ( (azb_darray_header*)(a) - 1 )

#define azb_darray_should_grow(a, num_elements) ( ((a) && azb_darray_get_length((a)) + (num_elements) > azb_darray_get_capacity((a))) ? 1 : 0 )

void* _azb_darray_resize(azb_darray_header* darray_header, int element_size, int new_capacity);
#define azb_darray_resize(a) ( ((a)) ? (a) = _azb_darray_resize(azb_darray_get_header((a)), sizeof(*(a)), azb_darray_get_capacity((a)) * AZB_DARRAY_DEFAULT_CAPACITY_SCALE) : (void)0 )
#define azb_darray_resize_to(a, new_capacity) ( ((a) && azb_darray_get_capacity((a)) < (new_capacity)) ? (a) = _azb_darray_resize(azb_darray_get_header((a)), *(a), (new_capacity)) : (void)0 )

void* _azb_darray_init(size_t element_size, int num_elements, int capacity);
#define azb_darray_default_init(type) ( _azb_darray_init(sizeof((type)), 0, AZB_DARRAY_DEFAULT_CAPACITY) )
#define azb_darray_init(element_size, num_elements, capacity) ( _azb_darray_init((element_size), (num_elements), (capacity)) )
#define azb_darray_free(a) ( (void)((a) ? free(azb_darray_get_header((a))) : (void)0), (a) = NULL )

#define azb_darray_push(a, item) ( (a) ? ((void)(azb_darray_should_grow((a), 1) ? azb_darray_resize((a)) : (void)0), (a)[azb_darray_get_header((a))->length++] = item) : (void)0 )
#define azb_darray_pop(a) ( (a)[--azb_darray_get_header((a))->length] )

void _azb_darray_del(azb_darray_header* darray, int index, int element_size, int num_elements);
#define azb_darray_del_from(a, index, num_elements) ( _azb_darray_del(azb_darray_get_header((a)), (index), sizeof(*(a)), (num_elements)) )
#define azb_darray_del_at(a, index) ( _azb_darray_del(azb_darray_get_header((a)), (index), sizeof(*(a)), 1) )
#define azb_darray_del_swap(a, index) ( (a)[(index)] = (a)[--(azb_darray_get_header((a))->length)] )

#endif
