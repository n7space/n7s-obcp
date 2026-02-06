#include "channels.h"
#include <string.h>

channel_queue_t channels[MAX_CHANNELS];

bool obcp_is_packet_available(const uint32_t channel)
{
    if (channel >= MAX_CHANNELS)
    {
        return false;
    }
    return channels[channel].count > 0;
}

bool obcp_get_channel_with_packet_available(const uint32_t *channel)
{
    if (channel == NULL)
    {
        return false;
    }
    
    for (uint32_t i = 0; i < MAX_CHANNELS; ++i)
    {
        if (channels[i].count > 0)
        {
            *(uint32_t *)channel = i;
            return true;
        }
    }
    
    return false;
}

bool obcp_can_send_packet(const uint32_t channel)
{
    if (channel >= MAX_CHANNELS)
    {
        return false;
    }
    return channels[channel].count < MAX_PACKETS;
}

bool obcp_send_packet(const uint32_t channel, const uint32_t length, const char *const data)
{
    if (channel >= MAX_CHANNELS || data == NULL)
    {
        return false;
    }
    
    if (length > MAX_PACKET_SIZE)
    {
        return false;
    }
    
    if (!obcp_can_send_packet(channel))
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

bool obcp_receive_packet(const uint32_t channel, const uint32_t *length, const char *data, uint32_t timeout_miliseconds)
{
    // Note: timeout is ignored in this mock implementation
    (void)timeout_miliseconds;
    
    if (channel >= MAX_CHANNELS || length == NULL || data == NULL)
    {
        return false;
    }
    
    if (!obcp_is_packet_available(channel))
    {
        return false;
    }
    
    channel_queue_t *queue = &channels[channel];
    packet_t *packet = &queue->packets[queue->tail];
    
    uint32_t buffer_size = *length;
    uint32_t copy_length = packet->length < buffer_size ? packet->length : buffer_size;
    
    memcpy((char *)data, packet->data, copy_length);
    *(uint32_t *)length = copy_length;
    
    queue->tail = (queue->tail + 1) % MAX_PACKETS;
    queue->count--;
    
    return true;
}

void queues_clear()
{
    memset(channels, 0, sizeof(channels));
}
