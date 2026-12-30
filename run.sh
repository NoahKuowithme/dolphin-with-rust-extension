#!/bin/sh
set -eu
root=$(CDPATH='' cd -- "$(dirname -- "$0")" && pwd)
if [ "$(readlink -f /usr/lib/x86_64-linux-gnu/libdolphinprivate.so.6)" != /usr/lib/x86_64-linux-gnu/libdolphinprivate.so.26.08.1 ]; then
    echo '僅支援 Dolphin 26.08.1，請先檢查新版介面。' >&2
    exit 1
fi
if [ ! -f "$root/build/generic/librftools.so" ]; then
    echo '請先依 README.md 編譯擴充。' >&2
    exit 1
fi
# Use KDE's current XWayland cursor, even if the parent still has an old theme.
if command -v xrdb >/dev/null && [ -n "${DISPLAY:-}" ]; then
    resources=$(xrdb -query 2>/dev/null | grep '^Xcursor\.' || true)
    theme=$(printf '%s\n' "$resources" | sed -n 's/^Xcursor.theme:[[:space:]]*//p')
    size=$(printf '%s\n' "$resources" | sed -n 's/^Xcursor.size:[[:space:]]*//p')
    if [ -n "$theme" ]; then export XCURSOR_THEME="$theme"; fi
    if [ -n "$size" ]; then export XCURSOR_SIZE="$size"; fi
fi
export QT_PLUGIN_PATH="$root/build${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}"
exec /usr/bin/dolphin -plugin rftools --new-window "$@"
