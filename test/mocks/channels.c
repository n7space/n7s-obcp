#include "channels.h"
#include "obcp_engine/obcpengine.h"
#include <string.h>

// Not exposeed in OBCP Engine header
extern obcp_engine_context_t obcp_engine_context;

channel_queue_t channels[MAX_CHANNELS];

bool mock_obcp_is_packet_available(const uint32_t channel)
{
    if (channel >= MAX_CHANNELS)
    {
        return false;
    }
    return channels[channel].count > 0;
}

bool mock_obcp_get_channel_with_packet_available(uint32_t *channel)
{
    if (channel == NULL)
    {
        return false;
    }

    for (uint32_t i = 0; i < MAX_CHANNELS; ++i)
    {
        if (channels[i].count > 0)
        {
            *channel = i;
            return true;
        }
    }

    return false;
}

bool mock_obcp_can_send_packet(const uint32_t channel)
{
    if (channel >= MAX_CHANNELS)
    {
        return false;
    }
    return channels[channel].count < MAX_PACKETS;
}

bool mock_obcp_send_packet(const uint32_t channel, const uint32_t length, const char *const data)
{
    if (channel >= MAX_CHANNELS || data == NULL)
    {
        return false;
    }

    if (length > MAX_PACKET_SIZE)
    {
        return false;
    }

    if (!mock_obcp_can_send_packet(channel))
    {
        return false;
    }

    channel_queue_t *queue = &channels[channel];
    packet_t *packet = &queue->packets[queue->head];

    packet->length = length;
    memcpy(packet->data, data, length);

    queue->head = (queue->head + 1) % MAX_PACKETS;
    queue->count++;

    return true;
}

bool mock_obcp_receive_packet(const uint32_t channel, uint32_t *length, char *data, uint32_t timeout_milliseconds)
{
    // Note: timeout is ignored in this mock implementation
    (void)timeout_milliseconds;

    if (channel >= MAX_CHANNELS || length == NULL || data == NULL)
    {
        return false;
    }

    if (!mock_obcp_is_packet_available(channel))
    {
        return false;
    }

    channel_queue_t *queue = &channels[channel];
    packet_t *packet = &queue->packets[queue->tail];

    uint32_t buffer_size = *length;
    uint32_t copy_length = packet->length < buffer_size ? packet->length : buffer_size;

    memcpy(data, packet->data, copy_length);
    *length = copy_length;

    queue->tail = (queue->tail + 1) % MAX_PACKETS;
    queue->count--;

    return true;
}

void queues_clear()
{
    memset(channels, 0, sizeof(channels));
}

void channels_init_context()
{
    obcp_engine_context.obcp_is_packet_available = mock_obcp_is_packet_available;
    obcp_engine_context.obcp_get_channel_with_packet_available = mock_obcp_get_channel_with_packet_available;
    obcp_engine_context.obcp_can_send_packet = mock_obcp_can_send_packet;
    obcp_engine_context.obcp_send_packet = mock_obcp_send_packet;
    obcp_engine_context.obcp_receive_packet = mock_obcp_receive_packet;
}
