#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *name;
    const char *desc;
    const char *name_es;
    const char *desc_es;
    uint32_t target;
    const char *group;
    const char *group_es;
} AchInfo;

int ach_count(void);
const AchInfo *ach_info(int i);
void ach_refresh(void);
int ach_have_save(void);
uint32_t ach_progress(int i);
int ach_done(int i);
int ach_done_count(void);
int ach_known_count(void);
const char *ach_slot_name(void);
uint32_t ach_playtime(void);
const char *ach_save_dir(void);
const char *ach_looked_in(void);

#ifdef __cplusplus
}
#endif