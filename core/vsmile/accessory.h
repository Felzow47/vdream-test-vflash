// SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
// SPDX-License-Identifier: GPL-3.0+

#ifndef ACCESSORY_H
#define ACCESSORY_H
#include "core.h"
#include "state.h"

/* What a few cartridges need besides the pad: a drawing tablet with memory in the cartridge (Art Studio),
 * or a keyboard with a mouse (PC Pal Island). They talk on the first pad's line. */

#define CART_RAM_START 0x200000
#define CART_RAM_SIZE 0x20000

extern uint16_t* g_cartRam; /* NULL when the cartridge has none */

/* layout: 'f' or 'g' for the French and German keyboards, 0 otherwise */
void Accessory_Select(Accessory kind, char layout, const char* savePath);
Accessory Accessory_Get(void);
void Accessory_Reset(void);
void Accessory_Awake(void); /* the pad just reached the game: say what is plugged in */
/* The Smart Keyboard is asked who it is before anything else. True while that lasts: the pad must stay quiet. */
bool Accessory_Greeting(void);
void Accessory_Hello(void);
void Accessory_Receive(uint8_t data);
void Accessory_Frame(void);
void Accessory_CartStore(uint32_t offset, uint16_t data);
void Accessory_SaveState(SaveStateWriter write);
bool Accessory_LoadState(SaveStateReader read);

void Accessory_SetPointer(int x, int y, bool down);
void Accessory_Key(uint8_t key, bool down);

#endif
