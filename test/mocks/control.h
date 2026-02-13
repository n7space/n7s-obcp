#ifndef MOCK_CONTROL_H
#define MOCK_CONTROL_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_STEPS 10

typedef struct
{
    uint32_t id;
    bool success;
} step_record_t;

extern uint32_t steps_count;
extern step_record_t steps[MAX_STEPS];
extern uint32_t current_step_id;
extern bool step_in_progress;
extern bool beginstep_should_fail;
extern bool endstep_should_fail;

bool mock_obcp_beginstep(const uint32_t id);
bool mock_obcp_endstep(const uint32_t id, const bool success);
void control_clear(void);
void control_set_beginstep_fail(bool should_fail);
void control_set_endstep_fail(bool should_fail);
void control_init_context();

#endif
