// This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
// The MIT License (MIT)
// Copyright (c) 2026 N7 Space sp. z o.o.
//
// Stub implementations of system calls for newlib with arm-none-eabi-gcc

#include <stdint.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>

#define SYS_WRITE0 0x04
#define SYS_WRITEC 0x03

// Environment variables (required by some newlib functions)
char *__env[1] = {0};
char **environ = __env;

int _close(int file)
{
    (void)file;
    return -1;
}

int _execve(char *name, char **argv, char **env)
{
    (void)name;
    (void)argv;
    (void)env;
    errno = ENOMEM;
    return -1;
}

void _exit(int status)
{
    while (1)
    {
        // Infinite loop for embedded system
    }
}

int _fork(void)
{
    errno = EAGAIN;
    return -1;
}

int _fstat(int file, struct stat *st)
{
    (void)file;
    st->st_mode = S_IFCHR;
    return 0;
}

int _getpid(void)
{
    return 1;
}

int _isatty(int file)
{
    (void)file;
    return 1;
}

int _kill(int pid, int sig)
{
    (void)pid;
    (void)sig;
    errno = EINVAL;
    return -1;
}

int _link(char *old, char *new)
{
    (void)old;
    (void)new;
    errno = EMLINK;
    return -1;
}

int _lseek(int file, int ptr, int dir)
{
    (void)file;
    (void)ptr;
    (void)dir;
    return 0;
}

int _open(const char *name, int flags, int mode)
{
    (void)name;
    (void)flags;
    (void)mode;
    return -1;
}

int _read(int file, char *ptr, int len)
{
    (void)file;
    (void)ptr;
    (void)len;
    return 0;
}

// Increase program data space (heap management)
extern char _heap_start; // Defined in linker script
extern char _heap_end; // Defined in linker script
static char *current_heap_top = 0;

caddr_t _sbrk(int incr)
{
    char *prev_heap_top;
    char *new_heap_top;
    if (current_heap_top == 0)
    {
        current_heap_top = &_heap_start;
    }

    new_heap_top = current_heap_top + incr;

    if (new_heap_top > &_heap_end)
    {
        errno = ENOMEM;
        return (caddr_t)-1;
    }

    prev_heap_top = current_heap_top;
    current_heap_top = new_heap_top;

    return (caddr_t)prev_heap_top;
}

int _stat(const char *file, struct stat *st)
{
    (void)file;
    st->st_mode = S_IFCHR;
    return 0;
}

int _times(void *buf)
{
    (void)buf;
    return -1;
}

int _unlink(char *name)
{
    (void)name;
    errno = ENOENT;
    return -1;
}

int _wait(int *status)
{
    (void)status;
    errno = ECHILD;
    return -1;
}

int _write(int file, char *ptr, int len)
{
    (void)file;
    
    // Use SYS_WRITEC to write one character at a time
    // This is the most reliable method for semihosting output
    for (int i = 0; i < len; i++) {
        __asm__ volatile(
            "mov r0, %[cmd]\n"
            "mov r1, %[chr]\n"
            "bkpt 0xAB\n"
            :
            : [cmd] "r"(SYS_WRITEC),
              [chr] "r"(&ptr[i])
            : "r0", "r1");
    }
    
    return len;
}

