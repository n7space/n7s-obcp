/* This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
 * The MIT License (MIT)
 * Copyright (c) 2026 N7 Space sp. z o.o.
 *
 */

#include "unity.h"
#include "port/micropython_embed.h"
#include "obcp_interface/obcpevents.h"
#include "test_script.h"

// Implementation of the necessary interfaces

#define MAX_EVENTS 10

uint32_t events_count = 0;
uint32_t events[MAX_EVENTS];

void obcp_send_event(uint32_t event_id)
{
    if (events_count < MAX_EVENTS)
    {
        events[events_count++] = event_id;
    }
}

void setUp(void)
{
    events_count = 0;
    for (uint32_t i = 0; i < MAX_EVENTS; ++i)
    {
        events[i] = 0;
    }
}

void tearDown(void)
{
    /* NOP */
}

// This array is the MicroPython GC heap.
static char heap[8 * 1024];

void test_eventsAreSent()
{
    static const char *script =
        "import obcpevents\n"
        "obcpevents.sendevent(42)\n"
        "obcpevents.sendevent(100)\n";
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    TEST_ASSERT_EQUAL(2, events_count);
    TEST_ASSERT_EQUAL(42, events[0]);
    TEST_ASSERT_EQUAL(100, events[1]);
}

void test_eventsAreSentPrecompiled()
{
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_mpy(test_script_mpy, test_script_mpy_len);
    mp_embed_deinit();

    TEST_ASSERT_EQUAL(3, events_count);
    TEST_ASSERT_EQUAL(2048, events[0]);
    TEST_ASSERT_EQUAL(1969, events[1]);
    TEST_ASSERT_EQUAL(512, events[2]);
}

int main()
{
    UNITY_BEGIN();

    RUN_TEST(test_eventsAreSent);
    RUN_TEST(test_eventsAreSentPrecompiled);

    return UNITY_END();
}
