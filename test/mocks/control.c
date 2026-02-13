#include "control.h"
#include "obcp_engine/obcpengine.h"

// Not exposeed in OBCP Engine header
extern obcp_engine_context_t obcp_engine_context;

uint32_t steps_count = 0;
step_record_t steps[MAX_STEPS];
uint32_t current_step_id = 0;
bool step_in_progress = false;
bool beginstep_should_fail = false;
bool endstep_should_fail = false;

bool mock_obcp_beginstep(const uint32_t id)
{
    if (beginstep_should_fail)
    {
        return false;
    }

    if (step_in_progress)
    {
        // A step is already in progress
        return false;
    }

    current_step_id = id;
    step_in_progress = true;
    return true;
}

bool mock_obcp_endstep(const uint32_t id, const bool success)
{
    if (endstep_should_fail)
    {
        return false;
    }

    if (!step_in_progress)
    {
        // No step in progress
        return false;
    }

    if (current_step_id != id)
    {
        // ID doesn't match the current step
        return false;
    }

    // Record the step
    if (steps_count < MAX_STEPS)
    {
        steps[steps_count].id = id;
        steps[steps_count].success = success;
        steps_count++;
    }
    else
    {
        return false;
    }

    step_in_progress = false;
    current_step_id = 0;
    return true;
}

void control_clear(void)
{
    steps_count = 0;
    current_step_id = 0;
    step_in_progress = false;
    beginstep_should_fail = false;
    endstep_should_fail = false;
    for (uint32_t i = 0; i < MAX_STEPS; ++i)
    {
        steps[i].id = 0;
        steps[i].success = false;
    }
}

void control_set_beginstep_fail(bool should_fail)
{
    beginstep_should_fail = should_fail;
}

void control_set_endstep_fail(bool should_fail)
{
    endstep_should_fail = should_fail;
}

void control_init_context()
{
    obcp_engine_context.obcp_beginstep = mock_obcp_beginstep;
    obcp_engine_context.obcp_endstep = mock_obcp_endstep;
}
