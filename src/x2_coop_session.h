#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Startup-only profile. X3 paths/bytes stay local; the mod agreement carries
 * the normalized resource identity and roster choice. */
bool X2CoopSessionEnable(const char *x3_rom,unsigned p1_character,char *error,size_t size);
bool X2CoopSessionDisable(void);
bool X2CoopSessionReady(void);
bool X2CoopSessionAssetIdentity(uint8_t digest[32]);
void X2CoopSessionMachineReset(void);
bool X2CoopSessionHardwareReset(void);
