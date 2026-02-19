#ifndef MOCK_CHANNELS_H
#define MOCK_CHANNELS_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define MAX_CHANNELS 10
#define MAX_PACKET_SIZE 32
#define MAX_PACKETS 3

typedef struct
{
    char data[MAX_PACKET_SIZE];
    uint32_t length;
} packet_t;

typedef struct
{
    packet_t packets[MAX_PACKETS];
    uint32_t head;
    uint32_t tail;
    uint32_t count;
} channel_queue_t;

extern channel_queue_t channels[MAX_CHANNELS];

bool mock_obcp_is_packet_available(const uint32_t channel);
bool mock_obcp_get_channel_with_packet_available(uint32_t *channel);
bool mock_obcp_can_send_packet(const uint32_t channel);
bool mock_obcp_send_packet(const uint32_t channel, const uint32_t length, const char *const data);
bool mock_obcp_receive_packet(const uint32_t channel, uint32_t *length, char *data, uint32_t timeout_milliseconds);

void queues_clear();
void channels_init_context();

#endif
