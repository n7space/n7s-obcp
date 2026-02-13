#include "obcpengine.h"

obcp_engine_context_t obcp_engine_context;

void* mp_state_ptr()
{
    return (void*)(obcp_engine_context.obcp_engine_get_thread_local_value(obcp_thread_local_value_index_mp_state));
}