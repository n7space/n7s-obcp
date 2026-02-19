/* This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
 * The MIT License (MIT)
 * Copyright (c) 2026 N7 Space sp. z o.o.
 *
 */

#include "unity.h"
#include "port/micropython_embed.h"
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
        "obcpcontrol.beginstep(42)\n"
        "obcpcontrol.endstep(42, True)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    TEST_ASSERT_EQUAL(1, steps_count);
    TEST_ASSERT_EQUAL(42, steps[0].id);
    TEST_ASSERT_TRUE(steps[0].success);
}

void test_precompiledStepsWork()
{
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_mpy(test_script_mpy, test_script_mpy_len);
    mp_embed_deinit();

    TEST_ASSERT_EQUAL(3, steps_count);
    TEST_ASSERT_EQUAL(100, steps[0].id);
    TEST_ASSERT_TRUE(steps[0].success);
    TEST_ASSERT_EQUAL(200, steps[1].id);
    TEST_ASSERT_FALSE(steps[1].success);
    TEST_ASSERT_EQUAL(300, steps[2].id);
    TEST_ASSERT_TRUE(steps[2].success);
}

void test_seriesOfStepsIsRecorded()
{
    static const char *script =
        "import obcpcontrol\n"
        "obcpcontrol.beginstep(10)\n"
        "obcpcontrol.endstep(10, True)\n"
        "obcpcontrol.beginstep(20)\n"
        "obcpcontrol.endstep(20, True)\n"
        "obcpcontrol.beginstep(30)\n"
        "obcpcontrol.endstep(30, False)\n"
        "obcpcontrol.beginstep(40)\n"
        "obcpcontrol.endstep(40, True)\n"
        "obcpcontrol.beginstep(50)\n"
        "obcpcontrol.endstep(50, False)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    TEST_ASSERT_EQUAL(5, steps_count);
    TEST_ASSERT_EQUAL(10, steps[0].id);
    TEST_ASSERT_TRUE(steps[0].success);
    TEST_ASSERT_EQUAL(20, steps[1].id);
    TEST_ASSERT_TRUE(steps[1].success);
    TEST_ASSERT_EQUAL(30, steps[2].id);
    TEST_ASSERT_FALSE(steps[2].success);
    TEST_ASSERT_EQUAL(40, steps[3].id);
    TEST_ASSERT_TRUE(steps[3].success);
    TEST_ASSERT_EQUAL(50, steps[4].id);
    TEST_ASSERT_FALSE(steps[4].success);
}

void test_exceptionIsRaised()
{
    static const char *script =
        "import obcpcontrol\n"
        "import obcpdatapool\n"
        "obcpdatapool.writeintparameter(1, 0)\n"
        "obcpcontrol.beginstep(100)\n"
        "try:\n"
        "    obcpcontrol.endstep(200, True)  # Wrong ID\n"
        "except RuntimeError:\n"
        "    obcpdatapool.writeintparameter(1, 12345)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify exception was caught by checking datapool parameter
    int32_t result;
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(1, &result));
    TEST_ASSERT_EQUAL(12345, result);

    // Verify no step was recorded due to endstep failure
    TEST_ASSERT_EQUAL(0, steps_count);
}

int main()
{
    control_init_context();
    datapool_init_context();

    UNITY_BEGIN();

    RUN_TEST(test_singleStepIsRecorded);
    RUN_TEST(test_precompiledStepsWork);
    RUN_TEST(test_seriesOfStepsIsRecorded);
    RUN_TEST(test_exceptionIsRaised);

    return UNITY_END();
}
