// SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
// SPDX-License-Identifier: GPL-3.0+

#include "core_texts.h"
#include <QCoreApplication>
#include <QStringList>

namespace
{
/* Only read by lupdate, which cannot find these in the core. */
[[maybe_unused]] const char* const kTexts[] = {
	QT_TRANSLATE_NOOP("CoreTexts", "Up"),
	QT_TRANSLATE_NOOP("CoreTexts", "Down"),
	QT_TRANSLATE_NOOP("CoreTexts", "Left"),
	QT_TRANSLATE_NOOP("CoreTexts", "Right"),
	QT_TRANSLATE_NOOP("CoreTexts", "Red"),
	QT_TRANSLATE_NOOP("CoreTexts", "Yellow"),
	QT_TRANSLATE_NOOP("CoreTexts", "Blue"),
	QT_TRANSLATE_NOOP("CoreTexts", "Green"),
	QT_TRANSLATE_NOOP("CoreTexts", "Enter"),
	QT_TRANSLATE_NOOP("CoreTexts", "Help"),
	QT_TRANSLATE_NOOP("CoreTexts", "Exit"),
	QT_TRANSLATE_NOOP("CoreTexts", "Orange"),
	QT_TRANSLATE_NOOP("CoreTexts", "Cloud"),
	QT_TRANSLATE_NOOP("CoreTexts", "Ball"),
	QT_TRANSLATE_NOOP("CoreTexts", "Mode1"),
	QT_TRANSLATE_NOOP("CoreTexts", "Mode2"),
	QT_TRANSLATE_NOOP("CoreTexts", "Mode3"),
	QT_TRANSLATE_NOOP("CoreTexts", "Return"),
	QT_TRANSLATE_NOOP("CoreTexts", "Escape"),
	QT_TRANSLATE_NOOP("CoreTexts", "Space"),
	QT_TRANSLATE_NOOP("CoreTexts", "Tab"),
	QT_TRANSLATE_NOOP("CoreTexts", "Backspace"),
	QT_TRANSLATE_NOOP("CoreTexts", "Delete"),
	QT_TRANSLATE_NOOP("CoreTexts", "Insert"),
	QT_TRANSLATE_NOOP("CoreTexts", "Home"),
	QT_TRANSLATE_NOOP("CoreTexts", "End"),
	QT_TRANSLATE_NOOP("CoreTexts", "PageUp"),
	QT_TRANSLATE_NOOP("CoreTexts", "PageDown"),
	QT_TRANSLATE_NOOP("CoreTexts", "Left Shift"),
	QT_TRANSLATE_NOOP("CoreTexts", "Left Ctrl"),
	QT_TRANSLATE_NOOP("CoreTexts", "Left Alt"),
	QT_TRANSLATE_NOOP("CoreTexts", "CapsLock"),
	QT_TRANSLATE_NOOP("CoreTexts", "Keypad Enter"),
	QT_TRANSLATE_NOOP("CoreTexts", "AC Back"),
	QT_TRANSLATE_NOOP("CoreTexts", "Left click"),
	QT_TRANSLATE_NOOP("CoreTexts", "Middle click"),
	QT_TRANSLATE_NOOP("CoreTexts", "Right click"),
	QT_TRANSLATE_NOOP("CoreTexts", "X1 click"),
	QT_TRANSLATE_NOOP("CoreTexts", "X2 click"),
	QT_TRANSLATE_NOOP("CoreTexts", "Keypad %1"),
	QT_TRANSLATE_NOOP("CoreTexts", "Pause / resume"),
	QT_TRANSLATE_NOOP("CoreTexts", "Reset"),
	QT_TRANSLATE_NOOP("CoreTexts", "Frame advance"),
	QT_TRANSLATE_NOOP("CoreTexts", "Full screen"),
	QT_TRANSLATE_NOOP("CoreTexts", "Save state"),
	QT_TRANSLATE_NOOP("CoreTexts", "Load state"),
	QT_TRANSLATE_NOOP("CoreTexts", "Next state slot"),
	QT_TRANSLATE_NOOP("CoreTexts", "Previous state slot"),
	QT_TRANSLATE_NOOP("CoreTexts", "Screenshot"),
	QT_TRANSLATE_NOOP("CoreTexts", "Fast forward (hold)"),
	QT_TRANSLATE_NOOP("CoreTexts", "Slow motion (hold)"),
	QT_TRANSLATE_NOOP("CoreTexts", "Speed up"),
	QT_TRANSLATE_NOOP("CoreTexts", "Speed down"),
	QT_TRANSLATE_NOOP("CoreTexts", "Normal speed"),
	QT_TRANSLATE_NOOP("CoreTexts", "Rewind (hold)"),
	QT_TRANSLATE_NOOP("CoreTexts", "Mute"),
	QT_TRANSLATE_NOOP("CoreTexts", "Volume up"),
	QT_TRANSLATE_NOOP("CoreTexts", "Volume down"),
	QT_TRANSLATE_NOOP("CoreTexts", "Next screen filter"),
	QT_TRANSLATE_NOOP("CoreTexts", "Bigger window"),
	QT_TRANSLATE_NOOP("CoreTexts", "Smaller window"),
	QT_TRANSLATE_NOOP("CoreTexts", "Higher resolution"),
	QT_TRANSLATE_NOOP("CoreTexts", "Lower resolution"),
	QT_TRANSLATE_NOOP("CoreTexts", "Show FPS"),
	QT_TRANSLATE_NOOP("CoreTexts", "Free camera on / off"),
	QT_TRANSLATE_NOOP("CoreTexts", "Free camera: reset"),
	QT_TRANSLATE_NOOP("CoreTexts", "Free camera: forward (hold)"),
	QT_TRANSLATE_NOOP("CoreTexts", "Free camera: back (hold)"),
	QT_TRANSLATE_NOOP("CoreTexts", "Free camera: left (hold)"),
	QT_TRANSLATE_NOOP("CoreTexts", "Free camera: right (hold)"),
	QT_TRANSLATE_NOOP("CoreTexts", "Free camera: up (hold)"),
	QT_TRANSLATE_NOOP("CoreTexts", "Free camera: down (hold)"),
	QT_TRANSLATE_NOOP("CoreTexts", "Free camera: look left (hold)"),
	QT_TRANSLATE_NOOP("CoreTexts", "Free camera: look right (hold)"),
	QT_TRANSLATE_NOOP("CoreTexts", "Free camera: look up (hold)"),
	QT_TRANSLATE_NOOP("CoreTexts", "Free camera: look down (hold)"),
	QT_TRANSLATE_NOOP("CoreTexts", "Quit"),
	QT_TRANSLATE_NOOP("CoreTexts", "No console is selected."),
	QT_TRANSLATE_NOOP("CoreTexts", "The file could not be opened. Check that it exists and that you can read it."),
	QT_TRANSLATE_NOOP("CoreTexts", "The archive does not contain a game for this console. Only .bin / .rom / .vsm files (V.Smile) or .cue / .bin / .iso / .chd discs (V.Flash) are used."),
	QT_TRANSLATE_NOOP("CoreTexts", "The archive could not be unpacked. It may be damaged, password protected, or the disk is full."),
	QT_TRANSLATE_NOOP("CoreTexts", "This build of VDream Reborn was compiled without support for that kind of file."),
	QT_TRANSLATE_NOOP("CoreTexts", "This file is not in the list of known games for this console. It may be a bad dump, a modified game or a different console's game. To run homebrew, use Run Homebrew or the -homebrew flag."),
	QT_TRANSLATE_NOOP("CoreTexts", "The game could not be read to check it. The file may be corrupt."),
	QT_TRANSLATE_NOOP("CoreTexts", "The BIOS file is missing. Put it where Settings > BIOS points to, or in the bios folder."),
	QT_TRANSLATE_NOOP("CoreTexts", "This might not be a valid game or BIOS, or it may be corrupt."),
	QT_TRANSLATE_NOOP("CoreTexts", "The game drew nothing; it may belong to another console"),
	QT_TRANSLATE_NOOP("CoreTexts", "No game is running"),
	QT_TRANSLATE_NOOP("CoreTexts", "The state file cannot be read or written"),
	QT_TRANSLATE_NOOP("CoreTexts", "Not a VDream Reborn state file"),
	QT_TRANSLATE_NOOP("CoreTexts", "The state was made by an incompatible version"),
	QT_TRANSLATE_NOOP("CoreTexts", "The state belongs to a different console"),
	QT_TRANSLATE_NOOP("CoreTexts", "The state belongs to a different game"),
	QT_TRANSLATE_NOOP("CoreTexts", "The state was made with a different BIOS"),
	QT_TRANSLATE_NOOP("CoreTexts", "The state file is damaged"),
	QT_TRANSLATE_NOOP("CoreTexts", "Out of memory"),
	QT_TRANSLATE_NOOP("CoreTexts", "Unknown error"),
	QT_TRANSLATE_NOOP("CoreTexts", "invalid opcode at %1"),
	QT_TRANSLATE_NOOP("CoreTexts", "invalid addressing mode at %1"),
	QT_TRANSLATE_NOOP("CoreTexts", "nearest"),
	QT_TRANSLATE_NOOP("CoreTexts", "linear"),
	QT_TRANSLATE_NOOP("CoreTexts", "frame"),
	QT_TRANSLATE_NOOP("CoreTexts", "stretch"),
	QT_TRANSLATE_NOOP("CoreTexts", "us"),
	QT_TRANSLATE_NOOP("CoreTexts", "uk"),
	QT_TRANSLATE_NOOP("CoreTexts", "french"),
	QT_TRANSLATE_NOOP("CoreTexts", "spanish"),
	QT_TRANSLATE_NOOP("CoreTexts", "german"),
	QT_TRANSLATE_NOOP("CoreTexts", "italian"),
	QT_TRANSLATE_NOOP("CoreTexts", "dutch"),
	QT_TRANSLATE_NOOP("CoreTexts", "portuguese"),
	QT_TRANSLATE_NOOP("CoreTexts", "chinese"),
};
} // namespace

QString CoreTexts::Shown(const QString& text)
{
	const QString keypad = "Keypad ";

	if (text.startsWith(keypad) && text.size() == keypad.size() + 1) /* digits and signs */
		return (QCoreApplication::translate("CoreTexts", "Keypad %1").arg(text.mid(keypad.size())));

	const int at = (int)text.lastIndexOf(" at ");

	if (text.startsWith("invalid ") && at > 0) /* a CPU fault: "invalid opcode at 01A2B3" */
		return (QCoreApplication::translate("CoreTexts", (text.left(at) + " at %1").toUtf8().constData()).arg(text.mid(at + 4)));
	return (QCoreApplication::translate("CoreTexts", text.toUtf8().constData()));
}

QString CoreTexts::ShownKeys(const QString& keys)
{
	QStringList shown;

	for (const QString& key : keys.split(',', Qt::SkipEmptyParts))
		shown << Shown(key.trimmed());
	return (shown.join(" / "));
}
