#include "time.h"
#include <string.h>

mock_time_t mock_time = {0, 0};

bool obcp_wait(const uint32_t milliseconds)
{
    mock_time.milliseconds += milliseconds;
    
    if (mock_time.milliseconds >= 1000)
    {
        mock_time.seconds += mock_time.milliseconds / 1000;
        mock_time.milliseconds = mock_time.milliseconds % 1000;
    }
    
    return true;
}

bool obcp_waituntil(const uint32_t seconds, const uint32_t milliseconds)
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

bool obcp_gettime(uint32_t *seconds, uint32_t *milliseconds)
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
