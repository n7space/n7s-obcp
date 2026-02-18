/* This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
 * The MIT License (MIT)
 * Copyright (c) 2026 N7 Space sp. z o.o.
 *
 */

#include "unity.h"
#include "port/micropython_embed.h"
#include "test_script.h"
#include "../mocks/channels.h"
#include "../mocks/datapool.h"
#include "obcpengine.h"
#include <string.h>

#define TEST_BUFFER_LENGTH (16)

void setUp(void)
{
    queues_clear();
    datapool_clear();
}

void tearDown(void)
{
    /* NOP */
}

// This array is the MicroPython GC heap.
static char heap[8 * 1024];

void test_receivePacket()
{
    static const char *script =
        "import obcppackets\n"
        "import obcpdatapool\n"
        "data = obcppackets.receivepacket(0, 100)\n"
        "if data:\n"
        "    value = data[0]\n"
        "else:\n"
        "    value = 0\n"
        "obcpdatapool.writeintparameter(1, value)\n";

    // C sends a packet
    const char payload[] = {42};
    TEST_ASSERT_TRUE(mock_obcp_send_packet(0, sizeof(payload), payload));

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify packet was consumed (no longer available)
    TEST_ASSERT_FALSE(mock_obcp_is_packet_available(0));

    // Verify received value
    int32_t received_value;
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(1, &received_value));
    TEST_ASSERT_EQUAL(42, received_value);
}

void test_sendPacket()
{
    static const char *script =
        "import obcppackets\n"
        "data = bytes([7, 8, 9])\n"
        "obcppackets.sendpacket(1, data)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // C verifies the packet was sent
    TEST_ASSERT_TRUE(mock_obcp_is_packet_available(1));
    char buffer[10];
    uint32_t length = sizeof(buffer);
    TEST_ASSERT_TRUE(mock_obcp_receive_packet(1, &length, buffer, 0));
    TEST_ASSERT_EQUAL(3, length);
    TEST_ASSERT_EQUAL(7, buffer[0]);
    TEST_ASSERT_EQUAL(8, buffer[1]);
    TEST_ASSERT_EQUAL(9, buffer[2]);
}

void test_sendMultipleChannels()
{
    static const char *script =
        "import obcppackets\n"
        "obcppackets.sendpacket(0, bytes([10]))\n"
        "obcppackets.sendpacket(1, bytes([20]))\n"
        "obcppackets.sendpacket(2, bytes([30]))\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify packets on all three channels
    TEST_ASSERT_TRUE(mock_obcp_is_packet_available(0));
    TEST_ASSERT_TRUE(mock_obcp_is_packet_available(1));
    TEST_ASSERT_TRUE(mock_obcp_is_packet_available(2));

    char buffer[10];
    uint32_t length = sizeof(buffer);
    TEST_ASSERT_TRUE(mock_obcp_receive_packet(0, &length, buffer, 0));
    TEST_ASSERT_EQUAL(10, buffer[0]);
    length = sizeof(buffer);
    TEST_ASSERT_TRUE(mock_obcp_receive_packet(1, &length, buffer, 0));
    TEST_ASSERT_EQUAL(20, buffer[0]);
    length = sizeof(buffer);
    TEST_ASSERT_TRUE(mock_obcp_receive_packet(2, &length, buffer, 0));
    TEST_ASSERT_EQUAL(30, buffer[0]);
}

void test_processPacketsInLoop()
{
    static const char *script =
        "import obcppackets\n"
        "for i in range(3):\n"
        "    data = obcppackets.receivepacket(0, 100)\n"
        "    if data:\n"
        "        value = data[0] + 1\n"
        "        obcppackets.sendpacket(1, bytes([value]))\n";

    // C sends three packets with values 5, 10, 15
    TEST_ASSERT_TRUE(mock_obcp_send_packet(0, 1, "\x05"));
    TEST_ASSERT_TRUE(mock_obcp_send_packet(0, 1, "\x0A"));
    TEST_ASSERT_TRUE(mock_obcp_send_packet(0, 1, "\x0F"));

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify processed packets on channel 1 (incremented by 1)
    char buffer[10];
    uint32_t length = sizeof(buffer);
    TEST_ASSERT_TRUE(mock_obcp_receive_packet(1, &length, buffer, 0));
    TEST_ASSERT_EQUAL(6, buffer[0]);
    length = sizeof(buffer);
    TEST_ASSERT_TRUE(mock_obcp_receive_packet(1, &length, buffer, 0));
    TEST_ASSERT_EQUAL(11, buffer[0]);
    length = sizeof(buffer);
    TEST_ASSERT_TRUE(mock_obcp_receive_packet(1, &length, buffer, 0));
    TEST_ASSERT_EQUAL(16, buffer[0]);
}

void test_sendFailureQueueFull()
{
    static const char *script =
        "import obcppackets\n"
        "import obcpdatapool\n"
        "success_count = 0\n"
        "for i in range(5):\n"
        "    try:\n"
        "        obcppackets.sendpacket(0, bytes([i]))\n"
        "        success_count += 1\n"
        "    except:\n"
        "        pass\n"
        "obcpdatapool.writeintparameter(10, success_count)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify only MAX_PACKETS (3) were successfully sent
    int32_t success_count;
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(10, &success_count));
    TEST_ASSERT_EQUAL(3, success_count);
}

void test_receiveFailureNoPacket()
{
    static const char *script =
        "import obcppackets\n"
        "import obcpdatapool\n"
        "data = obcppackets.receivepacket(0, 10)\n"
        "if data is None:\n"
        "    obcpdatapool.writeintparameter(20, 99)\n"
        "else:\n"
        "    obcpdatapool.writeintparameter(20, 1)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify None was returned (value 99)
    int32_t result;
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(20, &result));
    TEST_ASSERT_EQUAL(99, result);
}

void test_isPacketAvailable()
{
    static const char *script =
        "import obcppackets\n"
        "import obcpdatapool\n"
        "available_before = obcppackets.ispacketavailable(0)\n"
        "obcpdatapool.writeintparameter(30, 1 if available_before else 0)\n"
        "obcppackets.sendpacket(0, bytes([55]))\n"
        "available_after = obcppackets.ispacketavailable(0)\n"
        "obcpdatapool.writeintparameter(31, 1 if available_after else 0)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify before: not available, after: available
    int32_t before, after;
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(30, &before));
    TEST_ASSERT_EQUAL(0, before);
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(31, &after));
    TEST_ASSERT_EQUAL(1, after);
}

void test_canSendPacket()
{
    static const char *script =
        "import obcppackets\n"
        "import obcpdatapool\n"
        "can_send_before = obcppackets.cansendpacket(0)\n"
        "obcpdatapool.writeintparameter(40, 1 if can_send_before else 0)\n"
        "for i in range(3):\n"
        "    obcppackets.sendpacket(0, bytes([i]))\n"
        "can_send_after = obcppackets.cansendpacket(0)\n"
        "obcpdatapool.writeintparameter(41, 1 if can_send_after else 0)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify before: can send, after: cannot send (queue full)
    int32_t before, after;
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(40, &before));
    TEST_ASSERT_EQUAL(1, before);
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(41, &after));
    TEST_ASSERT_EQUAL(0, after);
}

void test_getChannelWithPacketAvailable()
{
    static const char *script =
        "import obcppackets\n"
        "import obcpdatapool\n"
        "channel_before = obcppackets.getchannelwithpacketavailable()\n"
        "if channel_before is None:\n"
        "    obcpdatapool.writeintparameter(50, 999)\n"
        "else:\n"
        "    obcpdatapool.writeintparameter(50, channel_before)\n"
        "obcppackets.sendpacket(2, bytes([11]))\n"
        "obcppackets.sendpacket(5, bytes([22]))\n"
        "channel_after = obcppackets.getchannelwithpacketavailable()\n"
        "if channel_after is not None:\n"
        "    obcpdatapool.writeintparameter(51, channel_after)\n";

    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_str(script);
    mp_embed_deinit();

    // Verify before: None (999), after: first channel (2)
    int32_t before, after;
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(50, &before));
    TEST_ASSERT_EQUAL(999, before);
    TEST_ASSERT_TRUE(mock_obcp_read_int_parameter(51, &after));
    TEST_ASSERT_EQUAL(2, after);
}

void test_precompiledPackets()
{
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);
    mp_embed_exec_mpy(test_script_mpy, test_script_mpy_len);
    mp_embed_deinit();

    // Verify packet was sent on channel 3
    TEST_ASSERT_TRUE(mock_obcp_is_packet_available(3));
    char buffer[10];
    uint32_t length = sizeof(buffer);
    TEST_ASSERT_TRUE(mock_obcp_receive_packet(3, &length, buffer, 0));
    TEST_ASSERT_EQUAL(4, length);
    TEST_ASSERT_EQUAL('T', buffer[0]);
    TEST_ASSERT_EQUAL('E', buffer[1]);
    TEST_ASSERT_EQUAL('S', buffer[2]);
    TEST_ASSERT_EQUAL('T', buffer[3]);
}

// Not exposeed in OBCP Engine header
extern obcp_engine_context_t obcp_engine_context;

int main()
{
    char buffer[TEST_BUFFER_LENGTH];
    channels_init_context();
    obcp_engine_context.obcp_engine_set_thread_local_value(obcp_thread_local_value_index_buffer, (uintptr_t)buffer);
    obcp_engine_context.obcp_engine_set_thread_local_value(obcp_thread_local_value_index_buffer_length, (uintptr_t)TEST_BUFFER_LENGTH);
    datapool_init_context();

    UNITY_BEGIN();

    RUN_TEST(test_receivePacket);
    RUN_TEST(test_sendPacket);
    RUN_TEST(test_sendMultipleChannels);
    RUN_TEST(test_processPacketsInLoop);
    RUN_TEST(test_sendFailureQueueFull);
    RUN_TEST(test_receiveFailureNoPacket);
    RUN_TEST(test_isPacketAvailable);
    RUN_TEST(test_canSendPacket);
    RUN_TEST(test_getChannelWithPacketAvailable);
    RUN_TEST(test_precompiledPackets);

    return UNITY_END();
}
