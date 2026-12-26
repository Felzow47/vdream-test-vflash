// SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
// SPDX-License-Identifier: GPL-3.0+

#include "accessory.h"
#include "controller.h"
#include "log.h"

/* A packet carries the pointer's place and button; the game reads the line once a picture, so a click
 * shorter than this many frames could be missed. */
#define HOLD_FRAMES 4
/* The album's index sits in the last 4 K words: writing it means a drawing was just saved. */
#define ALBUM_INDEX (CART_RAM_SIZE - 0x1000)
#define SAVE_DELAY 60
#define EVENTS 128

typedef struct
{
	int16_t x, y;
	bool down;
} Event;

uint16_t* g_cartRam;

static Accessory s_kind;
static char s_savePath[1200];
static int s_saveIn;
static Event s_events[EVENTS];
static uint32_t s_head, s_tail;
static int s_hold;
static int s_x, s_y, s_sentX, s_sentY;
static bool s_down;

static void WriteCart(void)
{
	FILE* file;

	s_saveIn = 0;
	if (!g_cartRam || !s_savePath[0])
		return;
	file = fopen(s_savePath, "wb");
	if (!file || fwrite(g_cartRam, sizeof(uint16_t), CART_RAM_SIZE, file) != CART_RAM_SIZE)
		Log_Error("VSmile", "Cannot write the cartridge's memory: %s", s_savePath);
	if (file)
		fclose(file);
}

void Accessory_Select(Accessory kind, const char* savePath)
{
	FILE* file;

	if (s_saveIn)
		WriteCart();
	free(g_cartRam);
	g_cartRam = NULL;
	s_kind	  = kind;
	snprintf(s_savePath, sizeof(s_savePath), "%s", savePath ? savePath : "");
	Accessory_Reset();
	if (kind != ACCESSORY_TABLET)
		return;
	g_cartRam = (uint16_t*)calloc(CART_RAM_SIZE, sizeof(uint16_t));
	file	  = g_cartRam && s_savePath[0] ? fopen(s_savePath, "rb") : NULL;
	if (file)
	{
		if (fread(g_cartRam, sizeof(uint16_t), CART_RAM_SIZE, file) != CART_RAM_SIZE)
			memset(g_cartRam, 0, CART_RAM_SIZE * sizeof(uint16_t));
		fclose(file);
	}
}

Accessory Accessory_Get(void)
{
	return (s_kind);
}

void Accessory_Reset(void)
{
	s_head = s_tail = 0;
	s_hold = 0;
	s_x = s_sentX = 160;
	s_y = s_sentY = 120;
	s_down = false;
}

void Accessory_CartStore(uint32_t offset, uint16_t data)
{
	g_cartRam[offset] = data;
	if (offset >= ALBUM_INDEX)
		s_saveIn = SAVE_DELAY;
}

void Accessory_SaveState(SaveStateWriter write)
{
	if (g_cartRam)
		write(g_cartRam, CART_RAM_SIZE * sizeof(uint16_t));
}

bool Accessory_LoadState(SaveStateReader read)
{
	Accessory_Reset();
	return (!g_cartRam || read(g_cartRam, CART_RAM_SIZE * sizeof(uint16_t)));
}

/* 0x40 | button, then the height on 8 bits and the width on 10, six bits a byte. */
static void SendPointer(int x, int y, bool down)
{
	s_sentX = x;
	s_sentY = y;
	Controller_QueueTx(0, 0x40 | down);
	Controller_QueueTx(0, (x >> 4) & 0x3f);
	Controller_QueueTx(0, ((x & 15) << 2) | ((y >> 6) & 3));
	Controller_QueueTx(0, y & 0x3f);
}

/* At most one message a frame, whole, and only on a free line. */
void Accessory_Frame(void)
{
	if (s_saveIn && --s_saveIn == 0)
		WriteCart();
	if (s_kind == ACCESSORY_NONE)
		return;
	if (s_hold > 0)
		s_hold--;
	if (!Controller_IsFree(0))
		return;
	if (s_head != s_tail && s_hold == 0)
	{
		const Event e = s_events[s_tail++ % EVENTS];

		SendPointer(e.x, e.y, e.down);
		s_hold = HOLD_FRAMES;
	}
	else if (s_head == s_tail && (s_x != s_sentX || s_y != s_sentY))
		SendPointer(s_x, s_y, s_down);
}

static void Push(Event e)
{
	if (s_head - s_tail < EVENTS)
		s_events[s_head++ % EVENTS] = e;
}

void Accessory_SetPointer(int x, int y, bool down)
{
	s_x = x < 0 ? 0 : x > 319 ? 319 : x;
	s_y = y < 0 ? 0 : y > 239 ? 239 : y;
	if (down != s_down)
		Push((Event){(int16_t)s_x, (int16_t)s_y, down});
	s_down = down;
}
