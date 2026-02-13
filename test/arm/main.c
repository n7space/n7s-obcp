#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "unity.h"
#include "port/micropython_embed.h"
#include "test_script.h"
#include "../mocks/datapool.h"

void setUp(void)
{
    datapool_clear();
}

void tearDown(void)
{
    /* NOP */
}

// This array is the MicroPython GC heap.
static char heap[8 * 1024];

void test_datapool()
{
    static const char *script =
        "import obcpdatapool\n"
        "value = obcpdatapool.readintparameter(1)\n"
        "result = value + 10\n"
        "obcpdatapool.writeintparameter(1, result)\n";

    // C sets initial value
    mock_obcp_write_int_parameter(1, 42);

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // C verifies the result (42 + 10 = 52)
    int32_t result;
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(1, &result));
    TEST_ASSERT_EQUAL(52, result);
}

void test_precompiledDatapool()
{
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_mpy(test_script_mpy, test_script_mpy_len);
    mp_embed_deinit();

    // Verify values written by precompiled script
    int32_t int_val;
    float float_val;
    bool bool_val;
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(100, &int_val));
    TEST_ASSERT_EQUAL(42, int_val);
    TEST_ASSERT_TRUE(mock_obcp_read_float_parameter(101, &float_val));
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 3.14f, float_val);
    TEST_ASSERT_TRUE(mock_obcp_read_bool_parameter(102, &bool_val));
    TEST_ASSERT_TRUE(bool_val);
}

int main()
{
    datapool_init_context();

    UNITY_BEGIN();

    RUN_TEST(test_datapool);
    RUN_TEST(test_precompiledDatapool);

    return UNITY_END();
}