#!/bin/bash
set -eu
root=$(CDPATH='' cd -- "$(dirname -- "$0")" && pwd)

if [ "$0" != /work/test-gui.sh ]; then
    exec /usr/bin/bwrap --unshare-all --die-with-parent --clearenv \
        --ro-bind /usr /usr --symlink usr/bin /bin --symlink usr/lib /lib --symlink usr/lib64 /lib64 \
        --ro-bind /etc/fonts /etc/fonts --ro-bind /etc/ld.so.cache /etc/ld.so.cache \
        --ro-bind /etc/alternatives /etc/alternatives --ro-bind /var/cache/fontconfig /var/cache/fontconfig \
        --ro-bind /etc/xdg /etc/xdg --ro-bind /etc/dbus-1 /etc/dbus-1 \
        --ro-bind /etc/machine-id /etc/machine-id --ro-bind /etc/localtime /etc/localtime \
        --ro-bind /etc/hosts /etc/hosts --ro-bind /etc/nsswitch.conf /etc/nsswitch.conf --ro-bind /etc/passwd /etc/passwd \
        --proc /proc --dev /dev --tmpfs /tmp --tmpfs /home --dir /home/test --dir /run/user \
        --setenv LANG zh_TW.UTF-8 --setenv USER test --setenv HOME /home/test --setenv PATH /usr/bin:/bin \
        --setenv XDG_RUNTIME_DIR /run/user --chdir /home/test --ro-bind "$root" /work \
        /bin/bash /work/test-gui.sh
fi

ulimit -c 0
if [ -z "${DBUS_SESSION_BUS_ADDRESS:-}" ]; then
    chmod 700 /run/user
    mkdir -m 1777 /tmp/.X11-unix
    export DISPLAY=:49 LIBGL_ALWAYS_SOFTWARE=1 QT_QPA_PLATFORM=xcb XDG_CURRENT_DESKTOP=KDE QT_QUICK_BACKEND=software
    export __EGL_VENDOR_LIBRARY_FILENAMES=/usr/share/glvnd/egl_vendor.d/50_mesa.json
    Xvfb :49 -screen 0 1280x800x24 -nolisten tcp -ac >/tmp/screen.log 2>&1 &
    sleep .5
    dbus-run-session -- /bin/bash /work/test-gui.sh 2>/tmp/session.log || {
        tail -n 12 /tmp/session.log >&2
        exit 1
    }
    exit 0
fi

mkdir "雙欄 A" B
printf 'A' > "雙欄 A/Sample.txt"
cp "雙欄 A/Sample.txt" B/
printf 'B' > B/Other.txt
/work/run.sh --split "$HOME/雙欄 A" "$HOME/B" >/tmp/dolphin.log 2>&1 &
trap 'tail -n 15 /tmp/dolphin.log >&2' ERR
id=$(timeout 8 xdotool search --limit 1 --sync --onlyvisible --class '^dolphin$')
xdotool windowfocus --sync "$id" windowsize "$id" 1140 690
sleep .8
xdotool key ctrl+a
sleep .2
xdotool key space
preview=$(timeout 4 xdotool search --sync --limit 1 --onlyvisible --name 'Sample.txt — 快速預覽')
xdotool windowfocus --sync "$preview" key space
sleep .3
if xdotool search --onlyvisible --name '快速預覽'; then exit 1; fi
echo 'Space 開關預覽通過'
xdotool windowfocus --sync "$id" key shift+68
compare=$(timeout 4 xdotool search --sync --limit 1 --onlyvisible --name '比較雙欄資料夾')
xdotool windowfocus --sync "$compare" key Escape
sleep .3
echo 'Shift+F2 雙欄比較通過'
xdotool windowfocus --sync "$id" key ctrl+a
sleep .25
xdotool key 68
sleep .3
xdotool type --delay 50 'a b'
xdotool key Return
sleep .5
test -f "$HOME/雙欄 A/a b.txt"
echo '重新命名含空格檔案通過'
xdotool windowfocus --sync "$id" key ctrl+f
sleep .25
xdotool type --delay 50 'a b'
if xdotool search --onlyvisible --name '快速預覽'; then exit 1; fi
echo '搜尋欄輸入空格未觸發預覽'
