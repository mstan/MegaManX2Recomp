#pragma once
#include <stddef.h>
struct RecompLauncherCGameInfo;
int X2NetplayActive(void);
void X2NetplayConfigureLauncher(struct RecompLauncherCGameInfo *info);
int X2NetplayPrepare(int from_lobby,char *reason,size_t capacity);
int X2NetplayReady(char *reason,size_t capacity);
/* Called by the trusted co-op activation, including adoption of a room plan. */
int X2NetplayApplyView(void);
void X2NetplayBeforeFrame(void);
void X2NetplayShutdown(void);
