// Save files in the Controller Pak, the memory card of the N64: see savefs_n64.c.
#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { SAVEFS_OK = 0, SAVEFS_NO_PAK = -1, SAVEFS_FULL = -2, SAVEFS_ERROR = -3 };

void gta2_savefs_ask(void); // at boot, before the engine: looks for a Controller Pak and, if there is none to save in, says so on screen
int gta2_savefs_init(void); // 1 if there is one; without it nothing else may be called
int gta2_savefs_count(void);
const char *gta2_savefs_name(int i);
uint32_t gta2_savefs_size(int i);
int gta2_savefs_load(const char *name, void *dst, uint32_t len);         // 0 = read
int gta2_savefs_store(const char *name, const void *data, uint32_t len); // SAVEFS_*. Everything but the saved games waits for the next flush
int gta2_savefs_pending(void); // 1 = something waits for it
int gta2_savefs_flush(void);   // SAVEFS_*

#ifdef __cplusplus
}
#endif
