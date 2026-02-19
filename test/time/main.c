/* This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
 * The MIT License (MIT)
 * Copyright (c) 2026 N7 Space sp. z o.o.
 *
 */

#include "unity.h"
#include "port/micropython_embed.h"
#include "test_script.h"
#include "../mocks/time.h"
#include "../mocks/datapool.h"

void setUp(void)
{
    time_clear();
    datapool_clear();
}

void tearDown(void)
{
    /* NOP */
}

// This array is the MicroPython GC heap.
static char heap[8 * 1024];

void test_wait()
{
    // Set initial time to non-zero value
    time_set(100, 500);
    
    static const char *script =
        "import obcptime\n"
        "obcptime.wait(250)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify that time has advanced by 250ms
    uint32_t seconds, milliseconds;
    TEST_ASSERT_TRUE(mock_obcp_gettime(&seconds, &milliseconds));
    TEST_ASSERT_EQUAL(100, seconds);
    TEST_ASSERT_EQUAL(750, milliseconds);
}

void test_wait_with_overflow()
{
    // Set initial time to non-zero value
    time_set(50, 900);
    
    static const char *script =
        "import obcptime\n"
        "obcptime.wait(300)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify that time has advanced by 300ms, with proper overflow handling
    uint32_t seconds, milliseconds;
    TEST_ASSERT_TRUE(mock_obcp_gettime(&seconds, &milliseconds));
    TEST_ASSERT_EQUAL(51, seconds);  // 50 + 1 (from overflow)
    TEST_ASSERT_EQUAL(200, milliseconds);  // (900 + 300) % 1000 = 200
}

void test_waituntil()
{
    // Set initial time to non-zero value
    time_set(200, 100);
    
    static const char *script =
        "import obcptime\n"
        "obcptime.waituntil(205, 500)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify that time is now at the target absolute time
    uint32_t seconds, milliseconds;
    TEST_ASSERT_TRUE(mock_obcp_gettime(&seconds, &milliseconds));
    TEST_ASSERT_EQUAL(205, seconds);
    TEST_ASSERT_EQUAL(500, milliseconds);
}

void test_waituntil_fails_on_past_time()
{
    // Set initial time to non-zero value
    time_set(300, 800);
    
    static const char *script =
        "import obcptime\n"
        "exception_caught = False\n"
        "try:\n"
        "    # Try to wait until a time in the past\n"
        "    obcptime.waituntil(100, 500)\n"
        "except RuntimeError as e:\n"
        "    exception_caught = True\n"
        "# If exception was caught, wait to a valid future time\n"
        "if exception_caught:\n"
        "    obcptime.waituntil(400, 0)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify that exception was caught and time was set to 400:0
    uint32_t seconds, milliseconds;
    TEST_ASSERT_TRUE(mock_obcp_gettime(&seconds, &milliseconds));
    TEST_ASSERT_EQUAL(400, seconds);
    TEST_ASSERT_EQUAL(0, milliseconds);
}

void test_gettime()
{
    // Set initial time to non-zero value
    time_set(1000, 250);
    
    static const char *script =
        "import obcptime\n"
        "import obcpdatapool\n"
        "s, ms = obcptime.gettime()\n"
        "obcpdatapool.writeintparameter(1, s)\n"
        "obcpdatapool.writeintparameter(2, ms)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // C code verifies the returned time values via datapool
    int32_t seconds, milliseconds;
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(1, &seconds));
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(2, &milliseconds));
    TEST_ASSERT_EQUAL(1000, seconds);
    TEST_ASSERT_EQUAL(250, milliseconds);
}

void test_wait_with_large_value()
{
    // Set initial time to non-zero value
    time_set(10, 50);
    
    static const char *script =
        "import obcptime\n"
        "obcptime.wait(5500)  # 5.5 seconds\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify proper handling of large millisecond values
    uint32_t seconds, milliseconds;
    TEST_ASSERT_TRUE(mock_obcp_gettime(&seconds, &milliseconds));
    TEST_ASSERT_EQUAL(15, seconds);  // 10 + 5
    TEST_ASSERT_EQUAL(550, milliseconds);  // 50 + 500
}

void test_precompiledTime()
{
    // Set and store initial time to non-zero value for precompiled test
    uint32_t initial_seconds = 1000;
    uint32_t initial_milliseconds = 200;
    time_set(initial_seconds, initial_milliseconds);
    
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_mpy(test_script_mpy, test_script_mpy_len);
    mp_embed_deinit();

    // Verify time progression from precompiled script
    // Script does: gettime, wait(500), waituntil(initial_s+2, initial_ms+100)
    uint32_t seconds, milliseconds;
    TEST_ASSERT_TRUE(mock_obcp_gettime(&seconds, &milliseconds));
    TEST_ASSERT_EQUAL(initial_seconds + 2, seconds);
    TEST_ASSERT_EQUAL(initial_milliseconds + 100, milliseconds);
}

int main()
{
    time_init_context();
    datapool_init_context();

    UNITY_BEGIN();

    RUN_TEST(test_wait);
    RUN_TEST(test_wait_with_overflow);
    RUN_TEST(test_waituntil);
    RUN_TEST(test_waituntil_fails_on_past_time);
    RUN_TEST(test_gettime);
    RUN_TEST(test_wait_with_large_value);
    RUN_TEST(test_precompiledTime);

    return UNITY_END();
}
