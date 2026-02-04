/* This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
 * The MIT License (MIT)
 * Copyright (c) 2026 N7 Space sp. z o.o.
 *
 * Original copyright:
 * This file is part of the MicroPython project, http://micropython.org/
 * The MIT License (MIT)
 * Copyright (c) 2022-2023 Damien P. George
 */

#include "port/micropython_embed.h"

static const char *script =
    "import obcpevents\n"
    "print('testing obcpevents module')\n"
    "obcpevents.sendevent(42)\n"
    "obcpevents.sendevent(100)\n"
    ;

// This array is the MicroPython GC heap.
static char heap[8 * 1024];

int main() {
    int stack_top;
    mp_embed_init(&heap[0], sizeof(heap), &stack_top);

    mp_embed_exec_str(script);

    mp_embed_deinit();

    return 0;
}
