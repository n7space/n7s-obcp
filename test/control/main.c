/* This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
 * The MIT License (MIT)
 * Copyright (c) 2026 N7 Space sp. z o.o.
 *
 */

#include "unity.h"
#include "port/micropython_embed.h"
#include "obcp_interface/obcpcontrol.h"
#include "test_script.h"
#include "../mocks/control.h"
#include "../mocks/datapool.h"

void setUp(void)
{
    control_clear();
    datapool_clear();
}

void tearDown(void)
{
    /* NOP */
}

// This array is the MicroPython GC heap.
static char heap[8 * 1024];

void test_singleStepIsRecorded()
{
    static const char *script =
        "import obcpcontrol\n"
        "obcpcontrol.step(42)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    TEST_ASSERT_EQUAL(1, steps_count);
    TEST_ASSERT_EQUAL(42, steps[0]);
    TEST_ASSERT_EQUAL(42, current_step);
}

void test_precompiledStepsWork()
{
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_mpy(test_script_mpy, test_script_mpy_len);
    mp_embed_deinit();

    TEST_ASSERT_EQUAL(3, steps_count);
    TEST_ASSERT_EQUAL(100, steps[0]);
    TEST_ASSERT_EQUAL(200, steps[1]);
    TEST_ASSERT_EQUAL(300, steps[2]);
    TEST_ASSERT_EQUAL(300, current_step);
}

void test_seriesOfStepsIsRecorded()
{
    static const char *script =
        "import obcpcontrol\n"
        "obcpcontrol.step(10)\n"
        "obcpcontrol.step(20)\n"
        "obcpcontrol.step(30)\n"
        "obcpcontrol.step(40)\n"
        "obcpcontrol.step(50)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    TEST_ASSERT_EQUAL(5, steps_count);
    TEST_ASSERT_EQUAL(10, steps[0]);
    TEST_ASSERT_EQUAL(20, steps[1]);
    TEST_ASSERT_EQUAL(30, steps[2]);
    TEST_ASSERT_EQUAL(40, steps[3]);
    TEST_ASSERT_EQUAL(50, steps[4]);
    TEST_ASSERT_EQUAL(50, current_step);
}

void test_exceptionIsRaised()
{
    // Configure mock to fail on next step
    control_set_fail(true);

    static const char *script =
        "import obcpcontrol\n"
        "import obcpdatapool\n"
        "exception_caught = False\n"
        "try:\n"
        "    obcpcontrol.step(999)\n"
        "except RuntimeError as e:\n"
        "    exception_caught = True\n"
        "    obcpdatapool.writeintparameter(1, 12345)\n"
        "if not exception_caught:\n"
        "    obcpdatapool.writeintparameter(1, 99999)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify no step was recorded due to failure
    TEST_ASSERT_EQUAL(0, steps_count);

    // Verify exception was caught by checking datapool parameter
    int32_t result;
    TEST_ASSERT_TRUE(obcp_read_int_parameter(1, &result));
    TEST_ASSERT_EQUAL(12345, result);
}

int main()
{
    UNITY_BEGIN();

    RUN_TEST(test_singleStepIsRecorded);
    RUN_TEST(test_precompiledStepsWork);
    RUN_TEST(test_seriesOfStepsIsRecorded);
    RUN_TEST(test_exceptionIsRaised);

    return UNITY_END();
}
