/* This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
 * The MIT License (MIT)
 * Copyright (c) 2026 N7 Space sp. z o.o.
 *
 */

#include "unity.h"
#include "port/micropython_embed.h"
#include "test_script.h"
#include "../mocks/io.h"
#include "../mocks/datapool.h"

void setUp(void)
{
    io_clear();
    datapool_clear();
}

void tearDown(void)
{
    /* NOP */
}

// This array is the MicroPython GC heap.
static char heap[8 * 1024];

void test_singleWrite()
{
    static const char *script =
        "import obcpio\n"
        "obcpio.write('Hello, World!')\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    TEST_ASSERT_EQUAL_STRING("Hello, World!", output_buffer);
}

void test_multipleWrites()
{
    static const char *script =
        "import obcpio\n"
        "obcpio.write('Temperature: ')\n"
        "temp = 42\n"
        "obcpio.write(str(temp))\n"
        "obcpio.write(' degrees, Pressure: ')\n"
        "pressure = 1013\n"
        "obcpio.write(str(pressure))\n"
        "obcpio.write(' hPa')\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    TEST_ASSERT_EQUAL_STRING("Temperature: 42 degrees, Pressure: 1013 hPa", output_buffer);
}

void test_precompiledWrite()
{
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_mpy(test_script_mpy, test_script_mpy_len);
    mp_embed_deinit();

    TEST_ASSERT_EQUAL_STRING("Status: Active, Count: 123", output_buffer);
}

void test_exceptionOnWriteFailure()
{
    // Configure mock to fail on write
    io_set_fail(true);

    static const char *script =
        "import obcpio\n"
        "import obcpdatapool\n"
        "exception_caught = False\n"
        "try:\n"
        "    obcpio.write('This will fail')\n"
        "except RuntimeError as e:\n"
        "    exception_caught = True\n"
        "    obcpdatapool.writeintparameter(1, 12345)\n"
        "if not exception_caught:\n"
        "    obcpdatapool.writeintparameter(1, 99999)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify exception was caught by checking datapool parameter
    int32_t result;
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(1, &result));
    TEST_ASSERT_EQUAL(12345, result);

    // Verify no output was written
    TEST_ASSERT_EQUAL(0, output_length);
}

int main()
{
    io_init_context();
    datapool_init_context();

    UNITY_BEGIN();

    RUN_TEST(test_singleWrite);
    RUN_TEST(test_multipleWrites);
    RUN_TEST(test_precompiledWrite);
    RUN_TEST(test_exceptionOnWriteFailure);

    return UNITY_END();
}
