#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "muchke.h"

static int get_config_path(char *buf, size_t size) {
    const char *home = getenv("HOME");
    if (!home) return -1;
    snprintf(buf, size, "%s/.config/muchke/packages.conf", home);
    return 0;
}

static int run_nix_cmd(const char *subcmd) {
    char cmd[2048];
    const char *git_bin = getenv("NP_GIT");
    if (git_bin && git_bin[0] != '\0') {
        snprintf(cmd, sizeof(cmd), "NP_RUNTIME=proot NP_GIT='%s' nix %s", git_bin, subcmd);
    } else {
        snprintf(cmd, sizeof(cmd), "NP_RUNTIME=proot nix %s", subcmd);
    }
    int rc = system(cmd);
    return (rc == 0) ? 0 : 1;
}

static void list_packages(void) {
    char path[512];
    if (get_config_path(path, sizeof(path)) != 0) return;

    FILE *f = fopen(path, "r");
    if (!f) {
        printf("neofetch (builtin)\nmisha (builtin)\n<any nixpkgs attr> (nix)\n");
        return;
    }

    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0' || line[0] == '#') continue;

        char *sep1 = strchr(line, '|');
        if (!sep1) continue;
        *sep1 = '\0';
        char *name = line;

        char *sep2 = strchr(sep1 + 1, '|');
        if (!sep2) continue;
        *sep2 = '\0';
        char *kind = sep1 + 1;

        printf("%s (%s)\n", name, kind);
    }

    fclose(f);
}

static int search_nix_packages(const char *query) {
    char subcmd[1536];
    snprintf(subcmd, sizeof(subcmd), "search nixpkgs %s", query);
    return run_nix_cmd(subcmd);
}

static int remove_nix_target(const char *target) {
    char subcmd[1536];
    snprintf(subcmd, sizeof(subcmd), "profile remove %s", target);
    return run_nix_cmd(subcmd);
}

static int run_single_target(const char *target) {
    char path[512];
    if (get_config_path(path, sizeof(path)) == 0) {
        FILE *f = fopen(path, "r");
        if (f) {
            char line[1024];
            while (fgets(line, sizeof(line), f)) {
                line[strcspn(line, "\r\n")] = '\0';
                if (line[0] == '\0' || line[0] == '#') continue;

                char *sep1 = strchr(line, '|');
                if (!sep1) continue;
                *sep1 = '\0';
                char *name = line;

                char *sep2 = strchr(sep1 + 1, '|');
                if (!sep2) continue;
                *sep2 = '\0';
                char *kind = sep1 + 1;
                char *value = sep2 + 1;

                if (strcmp(name, target) == 0) {
                    fclose(f);

                    if (strcmp(kind, "msg") == 0) {
                        printf("%s\n", value);
                        return 0;
                    }
                    if (strcmp(kind, "exec") == 0 || strcmp(kind, "build") == 0) {
                        int rc = system(value);
                        return (rc == 0) ? 0 : 1;
                    }
                    if (strcmp(kind, "aur") == 0) {
                        char cmd[1536];
                        snprintf(cmd, sizeof(cmd),
                                 "rm -rf /tmp/muchke_aur && git clone https://aur.archlinux.org/%s.git /tmp/muchke_aur && (cd /tmp/muchke_aur && makepkg -si)",
                                 value);
                        return (system(cmd) == 0) ? 0 : 1;
                    }
                    if (strcmp(kind, "apt") == 0) {
                        char cmd[1536];
                        snprintf(cmd, sizeof(cmd),
                                 "sudo apt-get update && sudo apt-get install -y %s",
                                 value);
                        return (system(cmd) == 0) ? 0 : 1;
                    }
                    if (strcmp(kind, "nix") == 0) {
                        char subcmd[1536];
                        snprintf(subcmd, sizeof(subcmd), "profile install %s", value);
                        return run_nix_cmd(subcmd);
                    }

                    fprintf(stderr, "error: unknown package type '%s' for %s\n", kind, name);
                    return 1;
                }
            }
            fclose(f);
        }
    }

    if (strcmp(target, "neofetch") == 0) {
        muchke_neofetch();
        return 0;
    }
    if (strcmp(target, "misha") == 0) {
        printf("%s\n", muchke_misha_greet());
        return 0;
    }

    char subcmd[1536];
    snprintf(subcmd, sizeof(subcmd), "profile install nixpkgs#%s", target);
    return run_nix_cmd(subcmd);
}

static void print_usage(void) {
    printf("Usage: muchke <option> [targets...]\n");
    printf("  -S <pkg...>     Install nixpkgs packages (or custom entries from packages.conf)\n");
    printf("  -Ss <query>     Search nixpkgs packages\n");
    printf("  -R <pkg...>     Remove installed Nix profile packages\n");
    printf("  -Sl             List custom entries from packages.conf\n");
    printf("  -V, --version   Show muchke version\n");
}

int main(int argc, char **argv) {
    muchke_init();

    if (argc < 2) {
        print_usage();
        return 1;
    }

    if (strcmp(argv[1], "-V") == 0 || strcmp(argv[1], "--version") == 0) {
        printf("muchke %s\n", muchke_version());
        return 0;
    }

    if (strcmp(argv[1], "-Sl") == 0) {
        list_packages();
        return 0;
    }

    if (strcmp(argv[1], "-Ss") == 0) {
        if (argc < 3) {
            fprintf(stderr, "error: no search query specified\n");
            return 1;
        }
        return search_nix_packages(argv[2]);
    }

    if (strcmp(argv[1], "-R") == 0) {
        if (argc < 3) {
            fprintf(stderr, "error: no targets specified to remove\n");
            return 1;
        }
        for (int i = 2; i < argc; i++) {
            if (remove_nix_target(argv[i]) != 0) {
                return 1;
            }
        }
        return 0;
    }

    if (strcmp(argv[1], "-S") == 0) {
        if (argc < 3) {
            fprintf(stderr, "error: no targets specified\n");
            return 1;
        }
        for (int i = 2; i < argc; i++) {
            if (run_single_target(argv[i]) != 0) {
                return 1;
            }
        }
        return 0;
    }

    print_usage();
    return 1;
}
