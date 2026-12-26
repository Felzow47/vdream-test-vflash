// SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
// SPDX-License-Identifier: GPL-3.0+

#ifndef ACCESSORY_H
#define ACCESSORY_H
#include "core.h"
#include "state.h"

/* What a cartridge may need besides the pad: a drawing tablet with memory in the cartridge (Art Studio),
 * which talks on the first pad's line. */

#define CART_RAM_START 0x200000
#define CART_RAM_SIZE 0x20000

extern uint16_t* g_cartRam; /* NULL when the cartridge has none */

void Accessory_Select(Accessory kind, const char* savePath);
Accessory Accessory_Get(void);
void Accessory_Reset(void);
void Accessory_Frame(void);
void Accessory_CartStore(uint32_t offset, uint16_t data);
void Accessory_SaveState(SaveStateWriter write);
bool Accessory_LoadState(SaveStateReader read);

void Accessory_SetPointer(int x, int y, bool down);

#endif
