#ifndef MOCK_IO_H
#define MOCK_IO_H

#include <stddef.h>
#include <stdbool.h>

#define MAX_OUTPUT_SIZE 1024

extern char output_buffer[MAX_OUTPUT_SIZE];
extern size_t output_length;
extern bool write_should_fail;

bool mock_obcp_write(const char *text, size_t length);
void io_clear(void);
void io_set_fail(bool should_fail);
void io_init_context();

#endif
