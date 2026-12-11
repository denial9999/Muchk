#include "muchke.h"

static int initialized = 0;

const char *muchke_version(void) {
    return MUCHKE_VERSION;
}

int muchke_init(void) {
    initialized = 1;
    return 0;
}
