#include <assert.h>
#include <string.h>
#include "muchke.h"

int main(void) {
    assert(strcmp(muchke_version(), "0.1.0") == 0);
    assert(muchke_init() == 0);
    return 0;
}
