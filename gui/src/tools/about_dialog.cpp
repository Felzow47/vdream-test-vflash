// SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
// SPDX-License-Identifier: GPL-3.0+

#include "about_dialog.h"
#include "app_paths.h"
#include <QCoreApplication>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPalette>
#include <QPixmap>
#include <QPushButton>
#include <QVBoxLayout>

#ifndef VDREAM_VERSION
#	define VDREAM_VERSION "2.0.0"
#endif

namespace
{
QLabel* TextLabel(const QString& html, QWidget* parent)
{
	auto* label = new QLabel(html, parent);

	label->setTextFormat(Qt::RichText);
	label->setWordWrap(true);
	label->setAlignment(Qt::AlignCenter);
	label->setOpenExternalLinks(true);
	label->setTextInteractionFlags(Qt::TextBrowserInteraction);
	return label;
}

QLabel* ImageLabel(const QString& file, int width, int maxHeight, QWidget* parent)
{
	auto* label = new QLabel(parent);
	QPixmap pixmap(AppPaths::AssetDir() + "/img/" + file);

	if (!pixmap.isNull())
	{
		pixmap.setDevicePixelRatio(1.0);
		label->setPixmap(
			pixmap.scaled(width, maxHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation));
	}
	label->setAlignment(Qt::AlignCenter);
	return label;
}
} // namespace

AboutDialog::AboutDialog(QWidget* parent) : QDialog(parent)
{
	setWindowTitle(tr("About VDream Reborn"));
	setModal(true);
	setMinimumWidth(640);

	const bool dark		 = palette().window().color().lightness() < 128;
	const QString link	 = dark ? "#8ab4f8" : "#0b57d0";
	const QString anchor = QStringLiteral("<a href=\"%1\" style=\"color:%2\">%3</a>");
	QPalette pal		 = palette();

	pal.setColor(QPalette::Link, QColor(link));
	pal.setColor(QPalette::LinkVisited, QColor(link));
	setPalette(pal);

	auto* layout = new QVBoxLayout(this);

	layout->setContentsMargins(28, 22, 28, 18);
	layout->setSpacing(14);
	layout->addWidget(ImageLabel("logo.png", 320, 80, this), 0, Qt::AlignHCenter);

	auto* version = TextLabel(tr("<span style=\"font-size:15pt;font-weight:600\">VDream Reborn</span> "
								 "<span style=\"font-size:12pt\">v%1</span>")
								  .arg(QStringLiteral(VDREAM_VERSION)),
							  this);

	layout->addWidget(version);
	layout->addWidget(TextLabel(
		tr("VDream Reborn is a free and open-source emulator and debugger for the VTech V.Smile family systems: V.Smile "
		   "(2004), V.Smile Baby (2006) and V.Flash / V.Smile Pro (2006). It runs original games and homebrew, "
		   "either as a core embedded in this window or as an external process, with a library for each system "
		   "and a settings menu that spares you from editing .ini files."),
		this));
	layout->addWidget(TextLabel(
		tr("VDream Reborn is a fork by %1, based on %2 by <b>FODSOFT</b> (N&eacute;o Foder&eacute; de Frutos).")
			.arg(anchor.arg("https://github.com/Felzow47", link, "<b>Felzow47</b>"),
				 anchor.arg("https://github.com/fodsoft/vdream", link, "<b>V.Dream</b>")),
		this));
	layout->addWidget(
		TextLabel(anchor.arg("https://fodsoft.com/vdream/compatibility", link, tr("Compatibility")) + " &nbsp;|&nbsp; " +
					  anchor.arg("https://github.com/Felzow47/vdream-reborn", link, tr("GitHub repository")) + " &nbsp;|&nbsp; " +
					  anchor.arg("https://github.com/Felzow47/vdream-reborn/blob/main/LICENSE", link, tr("License")),
				  this));

	auto* line = new QFrame(this);

	line->setFrameShape(QFrame::HLine);
	line->setFrameShadow(QFrame::Sunken);
	layout->addWidget(line);

	auto* footer = new QHBoxLayout();
	auto* credit = new QVBoxLayout();
	auto* legal	 = TextLabel(tr("VDream Reborn is an independent project and is not affiliated with, endorsed by, or in any "
								"way connected to FODSOFT&trade;, VTech&reg; or any of its subsidiaries or affiliates."),
							 this);
	auto* rights = TextLabel(tr("&copy; 2026 FODSOFT&trade;. N&eacute;o Foder&eacute; de Frutos.") +
								 QStringLiteral("<br>&copy; 2026 Felzow47 (VDream Reborn)."),
							 this);

	legal->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
	rights->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
	legal->setStyleSheet(QStringLiteral("font-size:8pt;"));
	rights->setStyleSheet(QStringLiteral("font-size:8pt;font-weight:600;"));
	credit->setSpacing(4);
	credit->addWidget(legal);
	credit->addWidget(rights);
	footer->setSpacing(16);
	footer->addWidget(ImageLabel("fodsoft.png", 96, 60, this), 0, Qt::AlignVCenter);
	footer->addLayout(credit, 1);
	layout->addLayout(footer);

	auto* buttons = new QHBoxLayout();
	auto* close	  = new QPushButton(tr("Close"), this);

	close->setDefault(true);
	close->setMinimumWidth(120);
	connect(close, &QPushButton::clicked, this, &QDialog::accept);
	buttons->addStretch();
	buttons->addWidget(close);
	buttons->addStretch();
	layout->addLayout(buttons);
	layout->setSizeConstraint(QLayout::SetFixedSize);
}
