#ifndef OBCP_DATAPOOL
#define OBCP_DATAPOOL

#include <stdint.h>
#include <stdbool.h>

bool obcp_read_int_parameter(uint32_t id, int32_t* value);
bool obcp_write_int_parameter(uint32_t id, int32_t value);

bool obcp_read_float_parameter(uint32_t id, float* value);
bool obcp_write_float_parameter(uint32_t id, float value);

bool obcp_read_bool_parameter(uint32_t id, bool* value);
bool obcp_write_bool_parameter(uint32_t id, bool value);

#endif
