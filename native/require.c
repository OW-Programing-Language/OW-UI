#include "graphics.h"
#include <stdio.h>
#include <stdlib.h>

int32_t owui_require(int32_t ok) {
    if (!ok) {
        fprintf(stderr, "OW UI native assertion failed\n");
        owgfx_close();
        exit(1);
    }
    return 1;
}
