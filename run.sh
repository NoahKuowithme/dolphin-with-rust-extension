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
export QT_PLUGIN_PATH="$root/build${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}"
exec /usr/bin/dolphin -plugin rftools --new-window "$@"
