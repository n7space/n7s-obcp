#include "time.h"
#include "obcp_engine/obcpengine.h"
#include <string.h>

// Not exposeed in OBCP Engine header
extern obcp_engine_context_t obcp_engine_context;

mock_time_t mock_time = {0, 0};

bool mock_obcp_wait(const uint32_t milliseconds)
{
    mock_time.milliseconds += milliseconds;
    
    if (mock_time.milliseconds >= 1000)
    {
        mock_time.seconds += mock_time.milliseconds / 1000;
        mock_time.milliseconds = mock_time.milliseconds % 1000;
    }
    
    return true;
}

bool mock_obcp_waituntil(const uint32_t seconds, const uint32_t milliseconds)
{
    if (seconds > mock_time.seconds || 
        (seconds == mock_time.seconds && milliseconds > mock_time.milliseconds))
    {
        mock_time.seconds = seconds;
        mock_time.milliseconds = milliseconds;
        return true;
    }
    
    return false;
}

bool mock_obcp_gettime(uint32_t *seconds, uint32_t *milliseconds)
{
    if (seconds == NULL || milliseconds == NULL)
    {
        return false;
    }
    
    *seconds = mock_time.seconds;
    *milliseconds = mock_time.milliseconds;
    
    return true;
}

void time_set(uint32_t seconds, uint32_t milliseconds)
{
    mock_time.seconds = seconds;
    mock_time.milliseconds = milliseconds;
}

void time_clear(void)
{
    mock_time.seconds = 0;
    mock_time.milliseconds = 0;
}

void time_init_context()
{
    obcp_engine_context.obcp_wait = mock_obcp_wait;
    obcp_engine_context.obcp_waituntil = mock_obcp_waituntil;
    obcp_engine_context.obcp_gettime = mock_obcp_gettime;
}
