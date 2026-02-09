#ifndef OBCP_CONTROL
#define OBCP_CONTROL

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Report execution of a step with the given ID.
 *
 * @param id Identifier of the control step to execute.
 *
 * @return bool True if successful, false otherwise.
 */
bool obcp_step(const uint32_t id);

#endif
