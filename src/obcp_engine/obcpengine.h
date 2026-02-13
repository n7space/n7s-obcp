#ifndef OBCP_ENGINE_H
#define OBCP_ENGINE_H

#include <stdint.h>
#include <py/mpstate.h>
#include "obcp_interface/obcpdatapool.h"
#include "obcp_interface/obcpevents.h"
#include "obcp_interface/obcpio.h"
#include "obcp_interface/obcpcontrol.h"
#include "obcp_interface/obcptime.h"
#include "obcp_interface/obcppackets.h"

typedef enum {
  obcp_thread_local_value_index_mp_state = 0  
} obcp_thread_local_value_index;

typedef uintptr_t (*obcp_engine_get_thread_local_value_t)(uint32_t index);

typedef struct {
    obcp_engine_get_thread_local_value_t obcp_engine_get_thread_local_value;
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

extern obcp_engine_context_t obcp_engine_context;

void* mp_state_ptr();

#endif