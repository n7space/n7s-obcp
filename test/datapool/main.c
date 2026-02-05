/* This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
 * The MIT License (MIT)
 * Copyright (c) 2026 N7 Space sp. z o.o.
 *
 */

#include "unity.h"
#include "port/micropython_embed.h"
#include "obcp_interface/obcpdatapool.h"
#include "test_script.h"
#include <string.h>

// Mock datapool implementation

#define MAX_DATAPOOL_ENTRIES 100

typedef struct {
    uint32_t id;
    enum {
        DATAPOOL_TYPE_INT,
        DATAPOOL_TYPE_FLOAT,
        DATAPOOL_TYPE_BOOL
    } type;
    union {
        int32_t int_value;
        float float_value;
        bool bool_value;
    } value;
} datapool_entry_t;

static datapool_entry_t datapool[MAX_DATAPOOL_ENTRIES];
static uint32_t datapool_count = 0;

static datapool_entry_t* find_or_create_entry(uint32_t id, int type) {
    // Find existing entry
    for (uint32_t i = 0; i < datapool_count; ++i) {
        if (datapool[i].id == id) {
            return &datapool[i];
        }
    }
    
    // Create new entry
    if (datapool_count < MAX_DATAPOOL_ENTRIES) {
        datapool_entry_t* entry = &datapool[datapool_count++];
        entry->id = id;
        entry->type = type;
        return entry;
    }
    
    return NULL;
}

int32_t obcp_read_int_parameter(uint32_t id) {
    datapool_entry_t* entry = find_or_create_entry(id, DATAPOOL_TYPE_INT);
    if (entry && entry->type == DATAPOOL_TYPE_INT) {
        return entry->value.int_value;
    }
    return 0;
}

void obcp_write_int_parameter(uint32_t id, int32_t value) {
    datapool_entry_t* entry = find_or_create_entry(id, DATAPOOL_TYPE_INT);
    if (entry) {
        entry->type = DATAPOOL_TYPE_INT;
        entry->value.int_value = value;
    }
}

float obcp_read_float_parameter(uint32_t id) {
    datapool_entry_t* entry = find_or_create_entry(id, DATAPOOL_TYPE_FLOAT);
    if (entry && entry->type == DATAPOOL_TYPE_FLOAT) {
        return entry->value.float_value;
    }
    return 0.0f;
}

void obcp_write_float_parameter(uint32_t id, float value) {
    datapool_entry_t* entry = find_or_create_entry(id, DATAPOOL_TYPE_FLOAT);
    if (entry) {
        entry->type = DATAPOOL_TYPE_FLOAT;
        entry->value.float_value = value;
    }
}

bool obcp_read_bool_parameter(uint32_t id) {
    datapool_entry_t* entry = find_or_create_entry(id, DATAPOOL_TYPE_BOOL);
    if (entry && entry->type == DATAPOOL_TYPE_BOOL) {
        return entry->value.bool_value;
    }
    return false;
}

void obcp_write_bool_parameter(uint32_t id, bool value) {
    datapool_entry_t* entry = find_or_create_entry(id, DATAPOOL_TYPE_BOOL);
    if (entry) {
        entry->type = DATAPOOL_TYPE_BOOL;
        entry->value.bool_value = value;
    }
}

void setUp(void)
{
    datapool_count = 0;
    memset(datapool, 0, sizeof(datapool));
}

void tearDown(void)
{
    /* NOP */
}

// This array is the MicroPython GC heap.
static char heap[8 * 1024];

// Tests
void test_intparameter()
{
    static const char *script =
        "import obcpdatapool\n"
        "value = obcpdatapool.readintparameter(1)\n"
        "result = value + 10\n"
        "obcpdatapool.writeintparameter(1, result)\n";
    
    // C sets initial value
    obcp_write_int_parameter(1, 42);
    
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();
    
    // C verifies the result (42 + 10 = 52)
    TEST_ASSERT_EQUAL(52, obcp_read_int_parameter(1));
}

void test_floatparameter()
{
    static const char *script =
        "import obcpdatapool\n"
        "value = obcpdatapool.readfloatparameter(4)\n"
        "result = value + 1.0\n"
        "obcpdatapool.writefloatparameter(4, result)\n";
    
    // C sets initial value
    obcp_write_float_parameter(4, 1.718f);
    
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();
    
    // C verifies the result (1.718 + 1.0 = 2.718)
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 2.718f, obcp_read_float_parameter(4));
}

void test_boolparameter()
{
    static const char *script =
        "import obcpdatapool\n"
        "value = obcpdatapool.readboolparameter(6)\n"
        "result = not value\n"
        "obcpdatapool.writeboolparameter(6, result)\n";
    
    // C sets initial value
    obcp_write_bool_parameter(6, false);
    
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();
    
    // C verifies the result (NOT false = true)
    TEST_ASSERT_TRUE(obcp_read_bool_parameter(6));
}

typedef enum {
    MODE_IDLE = 0,
    MODE_ACTIVE = 1,
    MODE_ERROR = 2
} Test_Modes_Enum;

void test_enumValues()
{
    // Micropython does not have a native support for enums
    // There is an abandoned PR to a micropython standard library
    // https://github.com/micropython/micropython-lib/pull/980
    static const char *script =
        "import obcpdatapool\n"
        "MODE_IDLE = 0\n"
        "MODE_ACTIVE = 1\n"
        "MODE_ERROR = 2\n"
        "mode = obcpdatapool.readintparameter(10)\n"
        "if mode == MODE_IDLE:\n"
        "    new_mode = MODE_ACTIVE\n"
        "elif mode == MODE_ACTIVE:\n"
        "    new_mode = MODE_ERROR\n"
        "else:\n"
        "    new_mode = MODE_IDLE\n"
        "obcpdatapool.writeintparameter(10, new_mode)\n";
    
    // C sets initial value
    obcp_write_int_parameter(10, (int)MODE_IDLE);
    
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();
    
    // C verifies the result: should be MODE_ACTIVE (1)
    TEST_ASSERT_EQUAL(MODE_ACTIVE, (Test_Modes_Enum)obcp_read_int_parameter(10));
}

void test_mockDatapool()
{
    static const char *script =
        "import obcpdatapool\n"
        "# Read initial values\n"
        "temp = obcpdatapool.readfloatparameter(20)\n"
        "pressure = obcpdatapool.readfloatparameter(21)\n"
        "count = obcpdatapool.readintparameter(22)\n"
        "# Compute new values\n"
        "avg_temp = (temp + 25.0) / 2.0\n"
        "new_pressure = pressure * 1.1\n"
        "new_count = count + 1\n"
        "# Write computed values\n"
        "obcpdatapool.writefloatparameter(23, avg_temp)\n"
        "obcpdatapool.writefloatparameter(24, new_pressure)\n"
        "obcpdatapool.writeintparameter(25, new_count)\n";
    
    // Initialize datapool with initial values
    obcp_write_float_parameter(20, 20.0f);  // temp
    obcp_write_float_parameter(21, 100.0f); // pressure
    obcp_write_int_parameter(22, 5);        // count
    
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();
    
    // Verify computed values
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 22.5f, obcp_read_float_parameter(23));  // avg_temp
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 110.0f, obcp_read_float_parameter(24));  // new_pressure
    TEST_ASSERT_EQUAL(6, obcp_read_int_parameter(25));                      // new_count
}

void test_precompiledDatapool()
{
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_mpy(test_script_mpy, test_script_mpy_len);
    mp_embed_deinit();
    
    // Verify values written by precompiled script
    TEST_ASSERT_EQUAL(42, obcp_read_int_parameter(100));
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 3.14f, obcp_read_float_parameter(101));
    TEST_ASSERT_TRUE(obcp_read_bool_parameter(102));
}

int main()
{
    UNITY_BEGIN();

    RUN_TEST(test_intparameter);
    RUN_TEST(test_floatparameter);
    RUN_TEST(test_boolparameter);
    RUN_TEST(test_enumValues);
    RUN_TEST(test_mockDatapool);
    RUN_TEST(test_precompiledDatapool);

    return UNITY_END();
}
