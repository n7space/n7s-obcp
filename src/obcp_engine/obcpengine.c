#include "obcpengine.h"
#include <py/mpstate.h>
#include "port/micropython_embed.h"

obcp_engine_context_t obcp_engine_context;

/* Implementation of mp_state pointer accessor, used by the modified MicroPython runtime */
void* mp_state_ptr();

void* mp_state_ptr()
{
    return (void*)(obcp_engine_context.obcp_engine_get_thread_local_value(obcp_thread_local_value_index_mp_state));
}

bool obcpengine_init(obcp_engine_context_t* context)
{
    obcp_engine_context = *context;
    return true;
}

bool obcpengine_execute_py(const char* const script, char* const heap, const size_t heap_size)
{
    mp_state_ctx_t mp_state_ctx;
    obcp_engine_context.obcp_engine_set_thread_local_value(obcp_thread_local_value_index_mp_state, (uintptr_t)&mp_state_ctx);

    int stack_top;

    mp_embed_init(&heap[0], heap_size, &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    return true;
}

bool obcpengine_execute_mpy(const uint8_t* const script, const size_t script_length, char* const heap, const size_t heap_size)
{
    mp_state_ctx_t mp_state_ctx;
    obcp_engine_context.obcp_engine_set_thread_local_value(obcp_thread_local_value_index_mp_state, (uintptr_t)&mp_state_ctx);

    int stack_top;

    mp_embed_init(&heap[0], heap_size, &stack_top);
    mp_embed_exec_mpy(script, script_length);
    mp_embed_deinit();

    return true;
}