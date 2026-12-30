# Dolphin with Rust Extension

Dolphin 的 RustyFiles 功能擴充。適用於 Kubuntu 的 Dolphin 26.08.1 x86_64。使用本機 Qt 6 和 Dolphin，無須啟動 AppImage。參照 [RustyFiles v1.3.4](https://github.com/gelenmedya/rustyfiles/releases/tag/v1.3.4) 的 Linux 版重新實作，並沿用 Dolphin 既有功能。

```sh
./run.sh /path/to/dir
```

啟動後點工具列或檔案右鍵選單中的 **RustyFiles**。只有這次啟動的 Dolphin 程序載入擴充。同一程序開出的其他視窗也會載入。結束這些視窗即可停止使用，不需解除安裝。正常執行 Dolphin 時仍會使用自己的偏好設定與歷史紀錄。

| 操作 | 用法 |
|---|---|
| 快速預覽 | 選取本機檔案後按空白鍵，開啟目前螢幕可用寬高各 85% 的無框浮層。點右上按鈕或按 F11 切換全螢幕，按空白鍵或 Esc 關閉。左右鍵可切換多選項目，單選時依同資料夾檔名切換。 |
| 音樂封面 | 優先顯示音檔內嵌正面封面，其次是其他內嵌圖片，再找同目錄的 cover、folder、front、albumart 圖片。支援 JPG、JPEG、PNG、WebP、AVIF。只讀取本機圖片。 |
| 比較雙欄 | F3 分割後按 Shift+F2。依相對路徑比較，檔案大小相同且時間差在兩秒內會再比 SHA-256。可在兩欄選取有差異的頂層項目。 |
| 即時搜尋檔名 | 在背景為目前目錄及子目錄建立記憶體索引，包含隱藏項目。輸入即篩選，每批顯示 500 筆。按 F5 反映檔案變動，關閉搜尋視窗即釋放索引。 |
| 檔案分析 | 重複檔以大小及 SHA-256 分組，略過硬連結的重複路徑。空間圖依檔案邏輯大小顯示前 20 項。點圖塊深入或預覽。 |
| 暫存架 | 從不同目錄加入或拖入檔案，再複製或拖出。移除只影響清單，關閉視窗後清空。 |
| 分頁群組 | 將本機分頁與雙欄路徑另存為新 JSON。載入會新增分頁。 |
| 照片、多欄瀏覽與排序 | 從目前目錄開啟下方面板。排序時按住 Shift 點另一欄，欄名旁顯示順位，再點可切換方向。切換目錄後重選功能以更新面板。 |
| 批次重新命名 | 支援正規表示式取代、`{name}` 和 `{nnn}` 流水號。先檢查預覽，套用後可在同一對話框復原。遇到已存在的目標不覆寫。 |
| 轉換格式 | 依選取檔案列出共同格式，按確認後在原資料夾建立新檔。支援圖片、PDF、常見音訊與影片、文字、表格和壓縮檔。音訊與影片使用本機 FFmpeg，壓縮檔用 bsdtar，PDF 轉圖與文字用 Poppler。 |
| 色彩標籤 | 使用 KDE 檔案標籤儲存色名，再次點選可取消。需檔案系統支援延伸屬性。 |
| 壓縮檔 | 選取一個 ZIP、7z、tar 或支援的壓縮 tar，點「編輯壓縮檔並另存」。可加入檔案、雙擊右欄改名，用 / 指定子目錄。只另存新檔，不覆寫原檔。加密、連結及特殊檔案不支援編輯。「在分頁瀏覽壓縮檔」仍為唯讀。 |
| 複製佇列 | 選取一般檔案或目錄，點「加入複製佇列」，確認目的地。可暫停、繼續或中斷目前項目。「檢視複製佇列」可重新開啟隱藏的進度視窗。中斷時保留目的地的隱藏 .rf-*.part 檔，重新加入相同來源與目的地即核對已寫入內容並續傳。 |

## 搬移目錄後啟動

在新的專案根目錄執行 `./run.sh "$PWD"`。若已開啟的 Dolphin 視窗未載入外掛，可在 KDE XWayland 使用 `QT_QPA_PLATFORM=xcb ./run.sh "$PWD"` 另開視窗。

若透過 Meta+E 開啟，請確認 KDE 設定中綁定的是「Dolphin（RustyFiles 功能）」。桌面入口的 Exec 必須指向目前的 install/dolphin-rustyfiles-wrapper。這支包裝程式會相對於自身位置尋找 build。若桌面入口已更新但快捷鍵仍嘗試開啟舊路徑，可在下次登入後重試。搬移後若要重編，請另外保留原有建置目錄並重新產生 CMake 快取。

## 範圍與限制

- 分頁、雙欄、網路位置、剪貼簿、Ctrl+C／Ctrl+V、垃圾桶與一般復原沿用 Dolphin。擴充限本機路徑。佇列依序處理檔案，不追蹤符號連結，不同步擁有者、ACL 或延伸屬性。既有同名檔內容不符時停止該項並保留原檔。關閉 Dolphin 不儲存佇列清單。
- 尚未移植全機常駐索引、Ferry、HyperDownload 或附加元件。這個版本的封面讀取使用本機 TagLib 2。
- 文字預覽上限 256 KiB。PDF 預覽使用 Qt PDF。音影片播放取決於 Qt Multimedia 和本機解碼器。Office 預覽與轉檔只取文字或首張工作表的值，未保留版面、公式、圖片及巨集。表格輸出請視為資料交換用，保留來源檔。
- 重新命名與色彩標籤會修改所選項目。轉檔關閉對話框後仍會繼續。擴充的檔案變動不進入 Dolphin 的 Ctrl+Z 歷史。
- 由 [Qt 的 -plugin 選項](https://doc.qt.io/qt-6/qguiapplication.html#supported-command-line-options) 載入，讀取選取狀態依賴 [Dolphin 26.08.1 私有介面](https://github.com/KDE/dolphin/blob/v26.08.1/src/views/dolphinview.h)。版本不合時啟動器會停止，應先核對介面再編譯。

## 重新編譯與測試

```sh
/usr/bin/cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
/usr/bin/cmake --build build -j 4
/usr/bin/ctest --test-dir build --output-on-failure
/bin/bash ./test-gui.sh
```

CTest 使用建置目錄下的暫存樣本。GUI 測試使用 bubblewrap、隔離的 D-Bus、Xvfb 和 xdotool，不連入目前桌面。

## 授權與致謝

- 本專案程式碼以 **GPL-2.0-or-later** 釋出，見 [LICENSE](LICENSE) 與 [LICENSES/](LICENSES/)。
- 外掛透過 Qt `-plugin` 載入系統 Dolphin，並連結 Dolphin 26.08.1 的 `libdolphinprivate`（KDE Dolphin，GPL-2.0-or-later）。
- 功能參照 [RustyFiles](https://github.com/gelenmedya/rustyfiles) v1.3.4 重新實作；上游為 MIT 授權，條款見 [LICENSES/RustyFiles-MIT.txt](LICENSES/RustyFiles-MIT.txt)。本專案未複製上游 Rust 原始碼。
- 執行時使用系統 Qt 6、KDE Frameworks、LibArchive、TagLib 等函式庫，各自依其授權條款散布。

## 相關分析文件

[`docs/analysis/`](docs/analysis/) 保存 Dolphin 與 RustyFiles 整合的靜態分析、Graphify 圖表與報告。分析對象是上述上游 commit，未隨本專案散布上游原始碼。
