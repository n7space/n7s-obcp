#ifndef MOCK_DATAPOOL_H
#define MOCK_DATAPOOL_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define MAX_DATAPOOL_ENTRIES 10

typedef struct
{
    uint32_t id;
    enum
    {
        DATAPOOL_TYPE_INT,
        DATAPOOL_TYPE_ENUM,
        DATAPOOL_TYPE_FLOAT,
        DATAPOOL_TYPE_BOOL
    } type;
    union
    {
        int32_t int_value;
        int32_t enum_value;
        float float_value;
        bool bool_value;
    } value;
} datapool_entry_t;

extern datapool_entry_t datapool[MAX_DATAPOOL_ENTRIES];
extern uint32_t datapool_count;

datapool_entry_t *datapool_find_or_create_entry(uint32_t id, int type);

bool mock_obcp_read_int_parameter(const uint32_t id, int32_t *value);
bool mock_obcp_write_int_parameter(const uint32_t id, const int32_t value);
bool mock_obcp_read_enum_parameter(const uint32_t id, int32_t *value);
bool mock_obcp_write_enum_parameter(const uint32_t id, const int32_t value);
bool mock_obcp_read_float_parameter(const uint32_t id, float *value);
bool mock_obcp_write_float_parameter(const uint32_t id, const float value);
bool mock_obcp_read_bool_parameter(const uint32_t id, bool *value);
bool mock_obcp_write_bool_parameter(const uint32_t id, const bool value);

void datapool_clear();
void datapool_init_context();

#endif