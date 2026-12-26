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
	uint8_t key; /* 0 = the pointer's button, else the code to send plus one */
} Event;

uint16_t* g_cartRam;

static Accessory s_kind;
static char s_layout;
static char s_savePath[1200];
static int s_saveIn;
static Event s_events[EVENTS];
static uint32_t s_head, s_tail;
static int s_hold;
static int s_x, s_y, s_sentX, s_sentY;
static bool s_down, s_sentDown;
static uint8_t s_arrows; /* PC Pal Island: one bit per KEY_ arrow held */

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

void Accessory_Select(Accessory kind, char layout, const char* savePath)
{
	FILE* file;

	if (s_saveIn)
		WriteCart();
	free(g_cartRam);
	g_cartRam = NULL;
	s_kind	  = kind;
	s_layout  = layout;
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
	s_down = s_sentDown = false;
	s_arrows = 0;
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

void Accessory_Awake(void)
{
	if (s_kind == ACCESSORY_PC)
		Controller_QueueTx(0, 0x54);
}

/* 0x40 | button, then the height on 8 bits and the width on 10, six bits a byte. */
static void SendPointer(int x, int y, bool down)
{
	int across = x, height = y;

	s_sentX	   = x;
	s_sentY	   = y;
	if (s_kind == ACCESSORY_PC)
	{
		/* that game spreads part of the tablet's range over the picture, and reads the button apart */
		across = (x * 5 + 200) / 8;
		height = (y * 5 + 450) / 8;
	}
	Controller_QueueTx(0, 0x40 | (s_kind == ACCESSORY_TABLET && down));
	Controller_QueueTx(0, (across >> 4) & 0x3f);
	Controller_QueueTx(0, ((across & 15) << 2) | ((height >> 6) & 3));
	Controller_QueueTx(0, height & 0x3f);
	if (s_kind == ACCESSORY_PC && down != s_sentDown)
		Controller_QueueTx(0, down ? 0xa5 : 0xa6);
	s_sentDown = down;
}

/* At most one message a frame, whole, and only on a free line: the game takes the byte after 0x43 as the key. */
void Accessory_Frame(void)
{
	if (s_saveIn && --s_saveIn == 0)
		WriteCart();
	if (s_kind == ACCESSORY_NONE)
		return;
	if (s_hold > 0)
		s_hold--;
	if (s_arrows)
		Accessory_SetPointer(s_x + 3 * ((s_arrows >> KEY_RIGHT & 1) - (s_arrows >> KEY_LEFT & 1)),
							 s_y + 3 * ((s_arrows >> KEY_DOWN & 1) - (s_arrows >> KEY_UP & 1)), s_down);
	if (!Controller_IsFree(0))
		return;
	if (s_head != s_tail && s_hold == 0)
	{
		const Event e = s_events[s_tail++ % EVENTS];

		if (e.key)
		{
			const uint8_t code = (uint8_t)(e.key - 1);

			Controller_QueueTx(0, 0x43);
			Controller_QueueTx(0, e.down ? code : code | 0xc0);
		}
		else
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
		Push((Event){(int16_t)s_x, (int16_t)s_y, down, 0});
	s_down = down;
}

/* Letters (upper case) and digits. A code is a place on the keyboard: the table is the
 * QWERTY one, and the French and German games read some places as other letters. */
static int PcCode(uint8_t key)
{
	static const uint8_t letters[26] = {0x24, 0x29, 0x2a, 0x22, 0x1a, 0x20, 0x21, 0x27, 0x05, 0x26, 0x35, 0x34, 0x2e,
										0x37, 0x04, 0x03, 0x1c, 0x18, 0x23, 0x19, 0x1e, 0x28, 0x1b, 0x2b, 0x1f, 0x2c};
	static const uint8_t digits[10]	 = {0x07, 0x0c, 0x0b, 0x0a, 0x08, 0x09, 0x0f, 0x0e, 0x01, 0x10};
	const char* moved				 = s_layout == 'f' ? "AQA ZWZ" : s_layout == 'g' ? "YZY" : "";

	if (key >= '0' && key <= '9')
		return (digits[key - '0']);
	if (key == KEY_BACKSPACE)
		return (0x3d); /* its first menu key: asks to quit an activity, opens the mouse games on the island */
	if (key < 'A' || key > 'Z')
		return (-1);
	if (key == 'M' && s_layout == 'f')
		return (0x33);
	for (; moved[0]; moved++)
		if (moved[0] == key && moved[1])
			return (letters[moved[1] - 'A']);
	return (letters[key - 'A']);
}

void Accessory_Key(uint8_t key, bool down)
{
	const int code = s_kind == ACCESSORY_PC ? PcCode(key) : -1;

	/* PC Pal Island ignores Enter, Space and the arrows: they stand in for the mouse instead. */
	if (s_kind == ACCESSORY_PC && (key == ' ' || key == '\r'))
		Accessory_SetPointer(s_x, s_y, down);
	else if (s_kind == ACCESSORY_PC && key >= KEY_LEFT && key <= KEY_DOWN)
		s_arrows = down ? s_arrows | 1 << key : s_arrows & ~(1 << key);
	if (code >= 0)
		Push((Event){0, 0, down, (uint8_t)(code + 1)});
}
