#ifndef MOCK_CONTROL_H
#define MOCK_CONTROL_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_STEPS 10

extern uint32_t steps_count;
extern uint32_t steps[MAX_STEPS];
extern uint32_t current_step;
extern bool step_should_fail;

bool obcp_step(const uint32_t id);
void control_clear(void);
void control_set_fail(bool should_fail);

#endif
