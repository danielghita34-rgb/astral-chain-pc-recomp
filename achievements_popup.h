// Pop-up notifications for achievements, styled like Astral Chain's futuristic HUD.
#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

void ach_popup_init(void);
void ach_popup_check(void);
void ach_popup_draw(void);
int  ach_popup_active(void);

#ifdef __cplusplus
}
#endif