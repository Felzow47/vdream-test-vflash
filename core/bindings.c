// SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
// SPDX-License-Identifier: GPL-3.0+

#include "bindings.h"
#include "config.h"
#include <stdio.h>
#include <string.h>

/* Gamepad colours follow the ones printed on an Xbox pad: Y yellow, X blue, B red, A green. */
static const BindingDef s_smile[] = {
	{"Up", INPUT_UP, "Up", "dpup", ""},
	{"Down", INPUT_DOWN, "Down", "dpdown", ""},
	{"Left", INPUT_LEFT, "Left", "dpleft", ""},
	{"Right", INPUT_RIGHT, "Right", "dpright", ""},
	{"Red", INPUT_RED, "Z", "b", ""},
	{"Yellow", INPUT_YELLOW, "X", "y", ""},
	{"Blue", INPUT_BLUE, "C", "x", ""},
	{"Green", INPUT_GREEN, "V", "a", ""},
	{"Enter", INPUT_ENTER, "Return,Keypad Enter", "start", ""},
	{"Help", INPUT_HELP, "H", "leftshoulder", ""},
	{"Exit", INPUT_EXIT, "Backspace", "back", ""},
	{"ABC", INPUT_ABC, "A", "rightshoulder", ""},
};

static const BindingDef s_flash[] = {
	{"Up", INPUT_UP, "Up", "dpup", ""},
	{"Down", INPUT_DOWN, "Down", "dpdown", ""},
	{"Left", INPUT_LEFT, "Left", "dpleft", ""},
	{"Right", INPUT_RIGHT, "Right", "dpright", ""},
	{"Red", INPUT_RED, "Z", "b", ""},
	{"Yellow", INPUT_YELLOW, "X", "y", ""},
	{"Blue", INPUT_BLUE, "C", "x", ""},
	{"Green", INPUT_GREEN, "V", "a", ""},
	{"Enter", INPUT_ENTER, "Return,Keypad Enter", "start", ""},
	{"Help", INPUT_HELP, "H", "lefttrigger", ""},
	{"Exit", INPUT_EXIT, "Backspace", "back", ""},
	{"ABC", INPUT_ABC, "A", "righttrigger", ""},
	{"A", INPUT_A, "1", "leftshoulder", ""},
	{"B", INPUT_B, "2", "rightshoulder", ""},
	{"C", INPUT_C, "3", "leftstick", ""},
	{"D", INPUT_D, "4", "rightstick", ""},
};

static const BindingDef s_baby[] = {
	{"Yellow", INPUT_BABY_YELLOW, "Z", "y", ""},	  {"Blue", INPUT_BABY_BLUE, "X", "x", ""},
	{"Orange", INPUT_BABY_ORANGE, "C", "leftshoulder", ""}, {"Green", INPUT_BABY_GREEN, "V", "a", ""},
	{"Red", INPUT_BABY_RED, "B", "b", ""},	  {"Cloud", INPUT_BABY_CLOUD, "A", "rightshoulder", ""},
	{"Ball", INPUT_BABY_BALL, "S", "dpup", ""},		  {"Exit", INPUT_BABY_EXIT, "Backspace", "back", ""},
	{"Mode1", INPUT_BABY_MODE1, "1", "dpleft", ""},	  {"Mode2", INPUT_BABY_MODE2, "2", "dpdown", ""},
	{"Mode3", INPUT_BABY_MODE3, "3", "dpright", ""},
};

static const HotkeyDef s_hotkeys[HK_COUNT] = {
	[HK_PAUSE]			 = {"Pause", "Pause / resume", "Escape,AC Back", ""},
	[HK_RESET]			 = {"Reset", "Reset", "F1", ""},
	[HK_FRAME_ADVANCE]	 = {"FrameAdvance", "Frame advance", "F10", ""},
	[HK_FULLSCREEN]		 = {"Fullscreen", "Full screen", "F11", ""},
	[HK_SAVE_STATE]		 = {"SaveState", "Save state", "F5", ""},
	[HK_LOAD_STATE]		 = {"LoadState", "Load state", "F7", ""},
	[HK_NEXT_SLOT]		 = {"NextSlot", "Next state slot", "F6", ""},
	[HK_PREV_SLOT]		 = {"PrevSlot", "Previous state slot", "F8", ""},
	[HK_SCREENSHOT]		 = {"Screenshot", "Screenshot", "F12", ""},
	[HK_FAST_FORWARD]	 = {"FastForward", "Fast forward (hold)", "Tab", ""},
	[HK_SLOW_MOTION]	 = {"SlowMotion", "Slow motion (hold)", "Left Shift", ""},
	[HK_SPEED_UP]		 = {"SpeedUp", "Speed up", "=", ""},
	[HK_SPEED_DOWN]		 = {"SpeedDown", "Speed down", "-", ""},
	[HK_SPEED_RESET]	 = {"SpeedReset", "Normal speed", "0", ""},
	[HK_REWIND]			 = {"Rewind", "Rewind (hold)", "R", ""},
	[HK_MUTE]			 = {"Mute", "Mute", "M", ""},
	[HK_VOLUME_UP]		 = {"VolumeUp", "Volume up", "Keypad +", ""},
	[HK_VOLUME_DOWN]	 = {"VolumeDown", "Volume down", "Keypad -", ""},
	[HK_NEXT_FILTER]	 = {"NextFilter", "Next screen filter", "F9", ""},
	[HK_SCALE_UP]		 = {"ScaleUp", "Bigger window", "PageUp", ""},
	[HK_SCALE_DOWN]		 = {"ScaleDown", "Smaller window", "PageDown", ""},
	[HK_RESOLUTION_UP]	 = {"ResolutionUp", "Higher resolution", "]", ""},
	[HK_RESOLUTION_DOWN] = {"ResolutionDown", "Lower resolution", "[", ""},
	[HK_SHOW_FPS]		 = {"ShowFps", "Show FPS", "F3", ""},
	[HK_FREECAM_TOGGLE]	 = {"FreeCam", "Free camera on / off", "F4", ""},
	[HK_FREECAM_RESET]	 = {"FreeCamReset", "Free camera: reset", "P", ""},
	[HK_FREECAM_FORWARD] = {"FreeCamForward", "Free camera: forward (hold)", "I", ""},
	[HK_FREECAM_BACK]	 = {"FreeCamBack", "Free camera: back (hold)", "K", ""},
	[HK_FREECAM_LEFT]	 = {"FreeCamLeft", "Free camera: left (hold)", "J", ""},
	[HK_FREECAM_RIGHT]	 = {"FreeCamRight", "Free camera: right (hold)", "L", ""},
	[HK_FREECAM_UP]		 = {"FreeCamUp", "Free camera: up (hold)", "O", ""},
	[HK_FREECAM_DOWN]	 = {"FreeCamDown", "Free camera: down (hold)", "U", ""},
	[HK_FREECAM_LOOK_LEFT]	 = {"FreeCamLookLeft", "Free camera: look left (hold)", "Keypad 4", ""},
	[HK_FREECAM_LOOK_RIGHT]	 = {"FreeCamLookRight", "Free camera: look right (hold)", "Keypad 6", ""},
	[HK_FREECAM_LOOK_UP]	 = {"FreeCamLookUp", "Free camera: look up (hold)", "Keypad 8", ""},
	[HK_FREECAM_LOOK_DOWN]	 = {"FreeCamLookDown", "Free camera: look down (hold)", "Keypad 2", ""},
	[HK_QUIT]			 = {"Quit", "Quit", "", ""},
};

const BindingDef* Bindings_Get(Console console, int* count)
{
	if (console == CONSOLE_VSMILEBABY)
	{
		*count = (int)(sizeof(s_baby) / sizeof(s_baby[0]));
		return (s_baby);
	}
	if (console == CONSOLE_VFLASH)
	{
		*count = (int)(sizeof(s_flash) / sizeof(s_flash[0]));
		return (s_flash);
	}
	*count = (int)(sizeof(s_smile) / sizeof(s_smile[0]));
	return (s_smile);
}

/* The V.Flash's A and B took L1 and R1, which Help and Menu had in older settings: those move to L2 and R2
 * (layout 3 had left them with nothing). The V.Smile Baby's three modes had no button. */
static void UpgradeShoulders(int layout)
{
	static const char* const shared[2][4] = {{"Help", "A", "leftshoulder", "lefttrigger"}, {"ABC", "B", "rightshoulder", "righttrigger"}};
	static const char* const modes[3]	  = {"dpleft", "dpdown", "dpright"};
	const char* flash = "Gamepad.VFlash";
	const char* baby  = "Gamepad.VSmileBaby";
	bool room = true;

	for (int i = 0; i < 2; i++)
	{
		const char* now = Config_GetStringGlobal(flash, shared[i][0], shared[i][3]);

		if ((layout == 3 && !now[0]) ||
			(strcmp(now, shared[i][2]) == 0 && strcmp(Config_GetStringGlobal(flash, shared[i][1], shared[i][2]), shared[i][2]) == 0))
			Config_SetString(flash, shared[i][0], shared[i][3]);
	}
	for (size_t i = 0; i < sizeof(s_baby) / sizeof(s_baby[0]); i++)
	{
		const char* pad = Config_GetStringGlobal(baby, s_baby[i].name, s_baby[i].pad);

		if (strncmp(s_baby[i].name, "Mode", 4) == 0)
			room = room && !pad[0];
		else
			for (int m = 0; m < 3; m++)
				room = room && !strstr(pad, modes[m]);
	}
	for (int m = 0; room && m < 3; m++)
	{
		char name[8];

		snprintf(name, sizeof(name), "Mode%d", m + 1);
		Config_SetString(baby, name, modes[m]);
	}
}

void Bindings_UpgradePads(void)
{
	static const char* const old[CONSOLE_COUNT][5][2] = {
		[CONSOLE_VSMILE]	 = {{"Red", "a"}, {"Yellow", "b"}, {"Blue", "x"}, {"Green", "y"}},
		[CONSOLE_VFLASH]	 = {{"Red", "a"}, {"Yellow", "b"}, {"Blue", "x"}, {"Green", "y"}},
		[CONSOLE_VSMILEBABY] = {{"Yellow", "x"}, {"Blue", "y"}, {"Orange", "b"}, {"Green", "a"}, {"Red", "leftshoulder"}},
	};

	const int layout = Config_GetInt("Gamepad", "Layout", 1);

	if (layout >= 4)
		return;
	for (int c = CONSOLE_VSMILE; layout < 2 && c < CONSOLE_COUNT; c++)
	{
		int count;
		const BindingDef* defs = Bindings_Get((Console)c, &count);
		char section[64];
		bool untouched = true;

		snprintf(section, sizeof(section), "Gamepad.%s", Console_Key((Console)c));
		/* two passes: change nothing unless every colour is still on the old default */
		for (int pass = 0; pass < 2; pass++)
			for (int i = 0; i < count && untouched; i++)
				for (int k = 0; k < 5 && old[c][k][0]; k++)
				{
					if (strcmp(defs[i].name, old[c][k][0]) != 0)
						continue;
					if (pass)
						Config_SetString(section, defs[i].name, defs[i].pad);
					else if (strcmp(Config_GetStringGlobal(section, defs[i].name, defs[i].pad), old[c][k][1]) != 0)
						untouched = false;
				}
	}
	UpgradeShoulders(layout);
	Config_SetInt("Gamepad", "Layout", 4);
}

const HotkeyDef* Hotkeys_Get(int* count)
{
	*count = HK_COUNT;
	return (s_hotkeys);
}
