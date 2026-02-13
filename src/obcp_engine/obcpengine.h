#ifndef OBCP_ENGINE_H
#define OBCP_ENGINE_H

#include <stdint.h>
#include <py/mpstate.h>

typedef enum {
  obcp_thread_local_value_index_mp_state = 0  
} obcp_thread_local_value_index;

typedef uintptr_t (*obcp_engine_get_thread_local_value_t)(uint32_t index);

typedef struct {
    obcp_engine_get_thread_local_value_t obcp_engine_get_thread_local_value;
} obcp_engine_context_t;

extern obcp_engine_context_t obcp_engine_context;

void* mp_state_ptr();

#endif