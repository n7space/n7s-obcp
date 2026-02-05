#include "datapool.h"
#include <string.h>

#define MAX_DATAPOOL_ENTRIES 100

datapool_entry_t datapool[MAX_DATAPOOL_ENTRIES];
uint32_t datapool_count = 0;

datapool_entry_t* datapool_find_or_create_entry(uint32_t id, int type) {
    // Find existing entry
    for (uint32_t i = 0; i < datapool_count; ++i) {
        if (datapool[i].id == id) {
            return &datapool[i];
        }
    }
    
    // Create new entry
    if (datapool_count < MAX_DATAPOOL_ENTRIES) {
        datapool_entry_t* entry = &datapool[datapool_count++];
        entry->id = id;
        entry->type = type;
        return entry;
    }
    
    return NULL;
}

int32_t obcp_read_int_parameter(uint32_t id) {
    datapool_entry_t* entry = datapool_find_or_create_entry(id, DATAPOOL_TYPE_INT);
    if (entry && entry->type == DATAPOOL_TYPE_INT) {
        return entry->value.int_value;
    }
    return 0;
}

void obcp_write_int_parameter(uint32_t id, int32_t value) {
    datapool_entry_t* entry = datapool_find_or_create_entry(id, DATAPOOL_TYPE_INT);
    if (entry) {
        entry->type = DATAPOOL_TYPE_INT;
        entry->value.int_value = value;
    }
}

float obcp_read_float_parameter(uint32_t id) {
    datapool_entry_t* entry = datapool_find_or_create_entry(id, DATAPOOL_TYPE_FLOAT);
    if (entry && entry->type == DATAPOOL_TYPE_FLOAT) {
        return entry->value.float_value;
    }
    return 0.0f;
}

void obcp_write_float_parameter(uint32_t id, float value) {
    datapool_entry_t* entry = datapool_find_or_create_entry(id, DATAPOOL_TYPE_FLOAT);
    if (entry) {
        entry->type = DATAPOOL_TYPE_FLOAT;
        entry->value.float_value = value;
    }
}

bool obcp_read_bool_parameter(uint32_t id) {
    datapool_entry_t* entry = datapool_find_or_create_entry(id, DATAPOOL_TYPE_BOOL);
    if (entry && entry->type == DATAPOOL_TYPE_BOOL) {
        return entry->value.bool_value;
    }
    return false;
}

void obcp_write_bool_parameter(uint32_t id, bool value) {
    datapool_entry_t* entry = datapool_find_or_create_entry(id, DATAPOOL_TYPE_BOOL);
    if (entry) {
        entry->type = DATAPOOL_TYPE_BOOL;
        entry->value.bool_value = value;
    }
}

void datapool_clear()
{
    datapool_count = 0;
    memset(datapool, 0, sizeof(datapool));
}