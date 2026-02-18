#ifndef OBCP_ENGINE_H
#define OBCP_ENGINE_H

#include <stdint.h>
#include <stddef.h>

#include "obcp_interface/obcpdatapool.h"
#include "obcp_interface/obcpevents.h"
#include "obcp_interface/obcpio.h"
#include "obcp_interface/obcpcontrol.h"
#include "obcp_interface/obcptime.h"
#include "obcp_interface/obcppackets.h"

/* IDs of thread-local data items */
typedef enum {
  obcp_thread_local_value_index_mp_state = 0,
  obcp_thread_local_value_index_buffer = 1,
  obcp_thread_local_value_index_buffer_length = 2,
  obcp_thread_local_value_index_max
} obcp_thread_local_value_index;

/* Thread local data access via functions, to facilitate mocking and compatibility */
typedef uintptr_t (*obcp_engine_get_thread_local_value_t)(uint32_t index);
typedef void (*obcp_engine_set_thread_local_value_t)(uint32_t index, uintptr_t value);

/* Global engine context */
typedef struct {
    /* thread-local data access */
    obcp_engine_get_thread_local_value_t obcp_engine_get_thread_local_value;
    obcp_engine_set_thread_local_value_t obcp_engine_set_thread_local_value;
    /* datapool */
    obcp_read_int_parameter_t obcp_read_int_parameter;
    obcp_write_int_parameter_t obcp_write_int_parameter;
    obcp_read_float_parameter_t obcp_read_float_parameter;
    obcp_write_float_parameter_t obcp_write_float_parameter;
    obcp_read_bool_parameter_t obcp_read_bool_parameter;
    obcp_write_bool_parameter_t obcp_write_bool_parameter;
    /* events */
    obcp_send_event_t obcp_send_event;
    /* io */
    obcp_write_t obcp_write;
    /* control */
    obcp_beginstep_t obcp_beginstep;
    obcp_endstep_t obcp_endstep;
    /* time */
    obcp_wait_t obcp_wait;
    obcp_waituntil_t obcp_waituntil;
    obcp_gettime_t obcp_gettime;
    /* packets */
    obcp_is_packet_available_t obcp_is_packet_available;
    obcp_get_channel_with_packet_available_t obcp_get_channel_with_packet_available;
    obcp_can_send_packet_t obcp_can_send_packet;
    obcp_send_packet_t obcp_send_packet;
    obcp_receive_packet_t obcp_receive_packet;
} obcp_engine_context_t;

bool obcpengine_init(obcp_engine_context_t* context);
bool obcpengine_execute_py(const char* const script, char* const heap, const size_t heap_size);
bool obcpengine_execute_mpy(const uint8_t* const script, const size_t script_length, char* const heap, const size_t heap_size);
bool obcpengine_provide_buffer(uint8_t* const buffer, const uint32_t length);

#endif