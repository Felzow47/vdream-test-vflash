// SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
// SPDX-License-Identifier: GPL-3.0+

/* Runs the V.Smile test cartridge with no window: a picture has to show up on its black screen, and move. */
#include "core.h"
#include "log.h"
#include "threads.h"
#include "vsmile/accessory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* A drawing kept in the album must be there the next time the cartridge is opened. */
static bool AlbumIsKept(void)
{
	static const char path[] = "vsmile_smoke.sav";
	bool kept;

	remove(path);
	Accessory_Select(ACCESSORY_TABLET, 0, path);
	Accessory_CartStore(0x8000, 0x1234);
	Accessory_CartStore(CART_RAM_SIZE - 1, 0x5678);
	Accessory_Select(ACCESSORY_NONE, 0, NULL);
	Accessory_Select(ACCESSORY_TABLET, 0, path);
	kept = g_cartRam && g_cartRam[0x8000] == 0x1234 && g_cartRam[CART_RAM_SIZE - 1] == 0x5678;
	Accessory_Select(ACCESSORY_NONE, 0, NULL);
	remove(path);
	return kept;
}

/* The Smart Keyboard says who it is, waits for the game's five bytes, then gives its country. */
static bool KeyboardIsKnown(void)
{
	bool known;

	Accessory_Select(ACCESSORY_KEYBOARD, 'f', NULL);
	known = Accessory_Greeting();
	for (int i = 0; i < 4; i++)
		Accessory_Receive(0x02);
	known = known && Accessory_Greeting();
	Accessory_Receive(0x60);
	known = known && !Accessory_Greeting();
	Accessory_Select(ACCESSORY_NONE, 0, NULL);
	return known && !Accessory_Greeting();
}

int main(int argc, char** argv)
{
	uint32_t* before = NULL;
	size_t pixels = 0, lit = 0;
	CoreStatus status;
	Frame f;

	if (argc != 2)
	{
		fprintf(stderr, "usage: vsmile_smoke vsmile_testrom.bin\n");
		return 2;
	}
	Log_Init();
	if (!AlbumIsKept())
	{
		fprintf(stderr, "the cartridge's memory is not kept\n");
		return 1;
	}
	Core_Init(CONSOLE_VSMILE);
	Core_SetHomebrew(true);
	Threads_Init(0);
	status = Core_OpenGame(argv[1], NULL, false);
	if (status != CORE_OK)
	{
		fprintf(stderr, "%s\n", Core_StatusText(status));
		return 1;
	}
	for (int i = 0; i < 120; i++)
	{
		Core_RunFrame();
		if (i != 60)
			continue;
		f = Core_GetFrame();
		pixels = (size_t)f.width * f.height;
		before = malloc(pixels * sizeof(*before));
		if (!before)
			return 1;
		memcpy(before, f.pixels, pixels * sizeof(*before));
	}
	if (!KeyboardIsKnown())
	{
		fprintf(stderr, "the Smart Keyboard is not recognised\n");
		return 1;
	}
	if (Core_GetFault())
	{
		fprintf(stderr, "the console stopped: %s\n", Core_GetFault());
		return 1;
	}
	f = Core_GetFrame();
	for (size_t i = 0; i < pixels; i++)
		lit += (f.pixels[i] & 0xffffff) != 0; /* alpha is always set */
	printf("%ux%u, %zu pixels lit\n", f.width, f.height, lit);
	if (!lit || !memcmp(before, f.pixels, pixels * sizeof(*before)))
	{
		fprintf(stderr, lit ? "the picture does not move\n" : "the screen is black\n");
		return 1;
	}
	free(before);
	Core_Shutdown();
	Threads_Shutdown();
	return 0;
}
