// SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
// SPDX-License-Identifier: GPL-3.0+

#ifndef VDREAM_CORE_TEXTS_H
#define VDREAM_CORE_TEXTS_H

#include <QString>

/* The core is plain C and only speaks English: its texts and the names it stores in vdcore.ini are
 * translated here, when they are shown. A new one has to be added to the list in core_texts.cpp. */
namespace CoreTexts
{
QString Shown(const QString& text);
QString ShownKeys(const QString& keys); /* "Escape,Keypad 4" as stored in vdcore.ini */
} // namespace CoreTexts

#endif
