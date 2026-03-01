#include <stdlib.h>
#include <stddef.h>

#include "ctl_log.h"


/**
  * Eventually move the below items to c template library standard header
  */
#define CTL_DEFAULT_SIZE 64
#define CTL_MEMORY_MULTIPLIER 1.5
#define CTL_MAX_MEMORY_LIMIT 10485760


typedef struct
{
    size_t capacity;
    size_t size;
} ctl_meta_t;

// Caller must supply a new pointer set to NULL or valid pointer, sending an 
// uninitialized pointer may cause segmentation fault or undefined behaviour.
int* ctl_allocate_storage(int* data)
{
    ctl_meta_t* meta = NULL; 
    size_t required_capacity = 0;
    if (NULL == data)
        required_capacity = CTL_DEFAULT_SIZE;
    else
    {
        meta = (ctl_meta_t*) data - 1;
        required_capacity = (size_t) meta->capacity  * CTL_MEMORY_MULTIPLIER + 1;
    }
    // Ensure requested size does not violate max capacity
    const size_t available_capacity = (size_t) CTL_MAX_MEMORY_LIMIT / sizeof(*data);
    if (available_capacity < required_capacity)
    {
        CTL_LOG(CTL_LOG_ERROR, "Memory required for %zu item(s) exceeds maximum allowed capacity of %zu item(s).\n", 
                required_capacity, available_capacity);
        exit(EXIT_FAILURE);
    }
    meta = (ctl_meta_t*) realloc(meta, sizeof(*data) * required_capacity + sizeof(ctl_meta_t));
    // Storage allocation failed, terminate
    if (NULL == meta)
    {
        CTL_LOG(CTL_LOG_ERROR, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    // Check if this was initial storage allocation.
    if (NULL == data)
        meta->size = 0;
    meta->capacity = required_capacity;
    CTL_LOG(CTL_LOG_DEBUG, "Memory allocated for %zu items...\n", meta->capacity);
    return (int*) (meta + 1);
}

int* ctl_push_value(int* data, int value)
{
    if (NULL == data)
        data = ctl_allocate_storage(data);
    ctl_meta_t* meta = (ctl_meta_t*) data - 1;
    if (meta->size >= meta->capacity)
    {
        data = ctl_allocate_storage(data);
        meta = (ctl_meta_t*) data - 1;
    }
    meta->size[data] = value;
    ++meta->size;
    return data;
}

size_t ctl_size(const int* data)
{
    if (NULL == data)
        return 0;
    ctl_meta_t* meta = (ctl_meta_t*) data - 1;
    return meta->size;
}

size_t ctl_capacity(const int* data)
{
    if (NULL == data)
        return 0;
    ctl_meta_t* meta = (ctl_meta_t*) data - 1;
    return meta->capacity;
}

int ctl_item_at(const int* data, const size_t index)
{
    if (NULL == data)
    {
        CTL_LOG(CTL_LOG_ERROR, "Index %zu out of bounds.\n", index);
        exit(EXIT_FAILURE);
    }
    if (ctl_size(data) < (index + 1))
    {
        CTL_LOG(CTL_LOG_ERROR, "Index %zu out of bounds for maximum size of %zu item(s).\n", index, ctl_size(data) - 1);
        exit(EXIT_FAILURE);
    }
    return data[index];
}

void ctl_free(int** data)
{
    if (NULL == data || NULL == *data)
    {
        CTL_LOG(CTL_LOG_ERROR, "Free requested for uninitialized container.\n");
        exit(EXIT_FAILURE);
    }
    ctl_meta_t* meta = (ctl_meta_t*) (*data) - 1;
    free(meta);
    *data = NULL;
}

int main(void)
{
    ctl_set_log_level(CTL_LOG_DEBUG);
    int* number = NULL;
//    number = ctl_allocate_storage(number);
    size_t index = 2400000;
    for(size_t i = 0; i < index; ++i)
    {
        number = ctl_push_value(number, (int) i);
    }
    CTL_LOG(CTL_LOG_INFO, "Container loaded with %zu items...\n", ctl_size(number));
    CTL_LOG(CTL_LOG_INFO, "Capacity: %zu, in use %zu.\n", ctl_capacity(number), ctl_size(number));
    CTL_LOG(CTL_LOG_INFO, "Item at index %zu: %d.\n", index, ctl_item_at(number, index - 1));
    ctl_free(&number);

    return 0;
}
