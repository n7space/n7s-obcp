#ifndef OBCP_IO
#define OBCP_IO

#include <stddef.h>
#include <stdbool.h>

/**
 * @brief Write a text string to the output.
 *
 * @param text Pointer to the text string to write.
 * @param length Length of the text string.
 *
 * @return bool True if successful, false otherwise.
 */
bool obcp_write(const char *text, size_t length);

#endif
