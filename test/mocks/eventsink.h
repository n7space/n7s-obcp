#ifndef MOCK_EVENT_SINK_H
#define MOCK_EVENT_SINK_H

#include <stdint.h>

#define MAX_EVENTS 10
extern uint32_t events_count;
extern uint32_t events[MAX_EVENTS];

void mock_obcp_send_event(const uint32_t event_id);
void events_clear();
void eventsink_init_context();

#endif
