#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/utsname.h>
#include <sys/sysinfo.h>
#include "muchke.h"

static void read_os_name(char *buf, size_t size) {
    FILE *f = fopen("/etc/os-release", "r");
    if (!f) {
        snprintf(buf, size, "Linux");
        return;
    }
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "PRETTY_NAME=", 12) == 0) {
            char *val = line + 12;
            size_t len = strlen(val);
            if (len > 0 && val[len - 1] == '\n') val[--len] = '\0';
            if (len >= 2 && val[0] == '"' && val[len - 1] == '"') {
                val[len - 1] = '\0';
                val++;
            }
            snprintf(buf, size, "%s", val);
            fclose(f);
            return;
        }
    }
    fclose(f);
    snprintf(buf, size, "Linux");
}

void muchke_neofetch(void) {
    struct utsname uts;
    struct sysinfo info;
    char os_name[128];
    char hostname[128] = "unknown";

    uname(&uts);
    sysinfo(&info);
    read_os_name(os_name, sizeof(os_name));
    gethostname(hostname, sizeof(hostname));

    const char *user = getenv("USER");
    const char *shell = getenv("SHELL");
    unsigned long total_mb = (info.totalram * info.mem_unit) / (1024 * 1024);
    unsigned long free_mb = (info.freeram * info.mem_unit) / (1024 * 1024);
    long up_mins = info.uptime / 60;

    printf("\033[1;36m   __  __ _   _  ____ _   _ _  _______ \033[0m  \033[1;32m%s@%s\033[0m\n", user ? user : "user", hostname);
    printf("\033[1;36m  |  \\/  | | | |/ ___| | | | |/ / ____|\033[0m  -------------------\n");
    printf("\033[1;36m  | |\\/| | | | | |   | |_| | ' /|  _|  \033[0m  \033[1;33mOS:\033[0m %s\n", os_name);
    printf("\033[1;36m  | |  | | |_| | |___|  _  | . \\| |___ \033[0m  \033[1;33mKernel:\033[0m %s %s\n", uts.sysname, uts.release);
    printf("\033[1;36m  |_|  |_|\\___/ \\____|_| |_|_|\\_\\_____|\033[0m  \033[1;33mUptime:\033[0m %ldh %ldm\n", up_mins / 60, up_mins % 60);
    printf("                                         \033[1;33mShell:\033[0m %s\n", shell ? shell : "unknown");
    printf("                                         \033[1;33mMemory:\033[0m %lu MiB free / %lu MiB total\n", free_mb, total_mb);
    printf("                                         \033[1;33mMuchke:\033[0m v%s\n\n", muchke_version());
}
