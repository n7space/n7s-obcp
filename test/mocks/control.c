#include "control.h"

uint32_t steps_count = 0;
uint32_t steps[MAX_STEPS];
uint32_t current_step = 0;
bool step_should_fail = false;

bool obcp_step(const uint32_t id)
{
    if (step_should_fail)
    {
        return false;
    }

    if (steps_count < MAX_STEPS)
    {
        steps[steps_count++] = id;
        current_step = id;
        return true;
    }

    return false;
}

void control_clear(void)
{
    steps_count = 0;
    current_step = 0;
    step_should_fail = false;
    for (uint32_t i = 0; i < MAX_STEPS; ++i)
    {
        steps[i] = 0;
    }
}

void control_set_fail(bool should_fail)
{
    step_should_fail = should_fail;
}
