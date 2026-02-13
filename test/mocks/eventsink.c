#include "eventsink.h"
#include "obcp_engine/obcpengine.h"

// Not exposeed in OBCP Engine header
extern obcp_engine_context_t obcp_engine_context;

uint32_t events_count = 0;
uint32_t events[MAX_EVENTS];

void mock_obcp_send_event(const uint32_t event_id)
{
    if (events_count < MAX_EVENTS)
    {
        events[events_count++] = event_id;
    }
}

void events_clear()
{
    events_count = 0;
    for (uint32_t i = 0; i < MAX_EVENTS; ++i)
    {
        events[i] = 0;
    }
}

void eventsink_init_context()
{
    obcp_engine_context.obcp_send_event = mock_obcp_send_event;
}