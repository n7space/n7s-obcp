#ifndef MOCK_TIME_H
#define MOCK_TIME_H

#include <stdint.h>
#include <stdbool.h>

typedef struct
{
    uint32_t seconds;
    uint32_t milliseconds;
} mock_time_t;

extern mock_time_t mock_time;

bool mock_obcp_wait(const uint32_t milliseconds);
bool mock_obcp_waituntil(const uint32_t seconds, const uint32_t milliseconds);
bool mock_obcp_gettime(uint32_t *seconds, uint32_t *milliseconds);

void time_set(uint32_t seconds, uint32_t milliseconds);
void time_clear(void);
void time_init_context();

#endif
