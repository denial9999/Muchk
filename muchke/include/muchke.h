#ifndef MUCHKE_H
#define MUCHKE_H

#ifdef __cplusplus
extern "C" {
#endif

#define MUCHKE_VERSION "0.1.0"

const char *muchke_version(void);
int muchke_init(void);
const char *muchke_misha_greet(void);
void muchke_neofetch(void);

#ifdef __cplusplus
}
#endif

#endif /* MUCHKE_H */
