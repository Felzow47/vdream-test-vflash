#!/usr/bin/env bash
# Prints what CHANGELOG.md says about a version: its own section (## 3.1.0), or "## Prochaine version" when it has none.
# shortcut: nothing notices a "Prochaine version" already published, rename it to its number after a release
set -euo pipefail
section()
{
	tr -d '\r' < CHANGELOG.md | awk -v title="## $1" '/^## / { on = ($0 == title); next } on' | sed '/./,$!d'
}
notes=$(section "$1")
[ -n "$notes" ] || notes=$(section "Prochaine version")
if [ -z "$notes" ]; then
	echo "::error::CHANGELOG.md says nothing about version $1: add a section '## $1' or '## Prochaine version'" >&2
	exit 1
fi
printf '%s\n' "$notes"
