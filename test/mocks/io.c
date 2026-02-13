#include "io.h"
#include "obcp_engine/obcpengine.h"
#include <string.h>

// Not exposeed in OBCP Engine header
extern obcp_engine_context_t obcp_engine_context;

char output_buffer[MAX_OUTPUT_SIZE];
size_t output_length = 0;
bool write_should_fail = false;

bool mock_obcp_write(const char *text, size_t length)
{
    if (write_should_fail)
    {
        return false;
    }

    if (output_length + length < MAX_OUTPUT_SIZE)
    {
        memcpy(output_buffer + output_length, text, length);
        output_length += length;
        output_buffer[output_length] = '\0';
        return true;
    }

    return false;
}

void io_clear(void)
{
    output_length = 0;
    write_should_fail = false;
    memset(output_buffer, 0, MAX_OUTPUT_SIZE);
}

void io_set_fail(bool should_fail)
{
    write_should_fail = should_fail;
}

void io_init_context()
{
    obcp_engine_context.obcp_write = mock_obcp_write;
}
