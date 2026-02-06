#include "datapool.h"
#include <string.h>

datapool_entry_t datapool[MAX_DATAPOOL_ENTRIES];
uint32_t datapool_count = 0;

datapool_entry_t *datapool_find_or_create_entry(uint32_t id, int type)
{
    // Find existing entry
    for (uint32_t i = 0; i < datapool_count; ++i)
    {
        if (datapool[i].id == id)
        {
            return &datapool[i];
        }
    }

    // Create new entry
    if (datapool_count < MAX_DATAPOOL_ENTRIES)
    {
        datapool_entry_t *entry = &datapool[datapool_count++];
        entry->id = id;
        entry->type = type;
        return entry;
    }

    return NULL;
}

bool obcp_read_int_parameter(const uint32_t id, const int32_t *value)
{
    if (value == NULL)
    {
        return false;
    }
    datapool_entry_t *entry = datapool_find_or_create_entry(id, DATAPOOL_TYPE_INT);
    if (entry && entry->type == DATAPOOL_TYPE_INT)
    {
        *(int32_t *)value = entry->value.int_value;
        return true;
    }
    return false;
}

bool obcp_write_int_parameter(const uint32_t id, const int32_t value)
{
    datapool_entry_t *entry = datapool_find_or_create_entry(id, DATAPOOL_TYPE_INT);
    if (entry)
    {
        entry->type = DATAPOOL_TYPE_INT;
        entry->value.int_value = value;
        return true;
    }
    return false;
}

bool obcp_read_float_parameter(const uint32_t id, const float *value)
{
    if (value == NULL)
    {
        return false;
    }
    datapool_entry_t *entry = datapool_find_or_create_entry(id, DATAPOOL_TYPE_FLOAT);
    if (entry && entry->type == DATAPOOL_TYPE_FLOAT)
    {
        *(float *)value = entry->value.float_value;
        return true;
    }
    return false;
}

bool obcp_write_float_parameter(const uint32_t id, const float value)
{
    datapool_entry_t *entry = datapool_find_or_create_entry(id, DATAPOOL_TYPE_FLOAT);
    if (entry)
    {
        entry->type = DATAPOOL_TYPE_FLOAT;
        entry->value.float_value = value;
        return true;
    }
    return false;
}

bool obcp_read_bool_parameter(const uint32_t id, const bool *value)
{
    if (value == NULL)
    {
        return false;
    }
    datapool_entry_t *entry = datapool_find_or_create_entry(id, DATAPOOL_TYPE_BOOL);
    if (entry && entry->type == DATAPOOL_TYPE_BOOL)
    {
        *(bool *)value = entry->value.bool_value;
        return true;
    }
    return false;
}

bool obcp_write_bool_parameter(const uint32_t id, const bool value)
{
    datapool_entry_t *entry = datapool_find_or_create_entry(id, DATAPOOL_TYPE_BOOL);
    if (entry)
    {
        entry->type = DATAPOOL_TYPE_BOOL;
        entry->value.bool_value = value;
        return true;
    }
    return false;
}

void datapool_clear()
{
    datapool_count = 0;
    memset(datapool, 0, sizeof(datapool));
}