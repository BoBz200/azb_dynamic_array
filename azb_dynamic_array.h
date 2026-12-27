/* 
 * This project is inspired and influenced by Sean Barrett's stb_ds https://github.com/nothings/stb/blob/master/stb_ds.h
 */
#ifndef AZB_DYNAMIC_ARRAY_H
#define AZB_DYNAMIC_ARRAY_H

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>


#define AZB_DARRAY_DEFAULT_CAPACITY 20
#define AZB_DARRAY_DEFAULT_CAPACITY_SCALE 2

typedef struct {
    size_t length;
    size_t capacity;
} azb_darray_header;

// ---allocate---
void* _azb_darray_alloc(size_t element_size, int num_elements, int capacity);
#define azb_darray_default_alloc(type) ( _azb_darray_init(sizeof((type)), 0, AZB_DARRAY_DEFAULT_CAPACITY) )
#define azb_darray_alloc(element_size, num_elements, capacity) ( _azb_darray_alloc((element_size), (num_elements), (capacity)) )

// ---resize---
#define azb_darray_should_grow(a, num_elements) ( (azb_darray_get_length((a)) + (num_elements) > azb_darray_get_capacity((a))) ? 1 : 0 )

void* _azb_darray_resize(azb_darray_header* darray_header, int element_size, int new_capacity);
#define azb_darray_resize_to(a, new_capacity) ( (azb_darray_get_capacity((a)) < (new_capacity)) ? (a) = _azb_darray_resize(azb_darray_get_header((a)), sizeof(*(a)), (new_capacity)) : (void)0 )
#define azb_darray_grow(a) ( (a) = _azb_darray_resize(azb_darray_get_header((a)), sizeof(*(a)), azb_darray_get_capacity((a)) * AZB_DARRAY_DEFAULT_CAPACITY_SCALE) )
#define azb_darray_grow_to(a, new_capacity) ( while(azb_darray_get_capacity((a)) < (new_capacity)) azb_darray_grow((a)) )

// ---deallocate---
#define azb_darray_dealloc(a) ( (void)((a) ? free(azb_darray_get_header((a))) : (void)0), (a) = NULL )

// ---getters---
#define azb_darray_get_length(a) ( azb_darray_get_header((a))->length )
#define azb_darray_get_capacity(a) ( azb_darray_get_header((a))->capacity )
#define azb_darray_get_header(a) ( (azb_darray_header*)(a) - 1 )

// ---push & pop---
#define azb_darray_push(a, item) ( (azb_darray_should_grow((a), 1) ? azb_darray_grow((a)) : (void)0), ((azb_darray_get_length((a)) < azb_darray_get_capacity((a))) ? (a)[(azb_darray_get_header((a))->length)++] = item : (void)0) )
#define azb_darray_pop(a) ( (a)[--(azb_darray_get_header((a))->length)] )

// ---shift---
void _azb_darray_shift_left(azb_darray_header* darray, int element_size, size_t index, int num_elements);
void _azb_darray_shift_right(azb_darray_header* header, int element_size, size_t index, int num_elements);

// ---deletion---
#define azb_darray_del_from(a, index, num_elements) ( _azb_darray_shift_left(azb_darray_get_header((a)), sizeof(*(a)), (index) + (num_elements), (num_elements)) )
#define azb_darray_del_at(a, index) ( azb_darray_del_from((a), (index), 1) )
#define azb_darray_del_swap(a, index) ( (a)[(index)] = (a)[--(azb_darray_get_header((a))->length)] )

#define azb_darray_clear(a) ( azb_darray_get_header((a))->length = 0 )

// ---insertion---
#define azb_darray_insert_at(a, item, index) ( (azb_darray_should_grow((a), 1) ? azb_darray_grow((a)) : (void)0 ), ((azb_darray_get_length((a)) < azb_darray_get_capacity((a))) ? (_azb_darray_shift_right(azb_darray_get_header((a)), sizeof(*(a)), (index), 1) ,(a)[(index)] = (item)) : (void)0) )
#define azb_darray_unordered_insert_at(a, item, index) ( (azb_darray_should_grow((a), 1) ? azb_darray_grow((a)) : (void)0), (azb_darray_get_length((a)) < azb_darray_get_capacity((a))) ? ((a)[(azb_darray_get_header((a))->length)++] = (a)[(index)] ,(a)[(index)] = (item)) : (void)0 )

#endif
