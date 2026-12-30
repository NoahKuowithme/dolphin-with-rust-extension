# Dolphin 與 RustyFiles 整合分析

日常入口為 ~/.local/bin/dolphin-rustyfiles。它會啟動原本的 Dolphin 26.08.1，從工作目錄載入 Qt 外掛。此輪未切換外掛或更改桌面設定。

[上游 v1.3.4](https://github.com/gelenmedya/rustyfiles/tree/2b7940947639e814be8354182bf47145d4df56d2) 僅取 Rust 原始碼及 Cargo.toml，沒有完整建置 AppImage。本機 AppImage 的 SHA-256 為 63df651b6523542da913d281d8fcc0a7e28fc1980402aa7ad71f191155383ffb。

## 建議順序

1. 保留 Qt 事件、視窗及 Dolphin 選取處理。詳見 [外掛邊界](bridge.md)。既有外掛依賴 Dolphin 私有介面，升級後須重驗。
2. 優先試接唯讀差異預覽。現有 analysis.cpp 第 153–162 行列出兩欄檔案狀態與路徑。可讓 Rust 的 [filediff.rs](https://github.com/gelenmedya/rustyfiles/blob/2b7940947639e814be8354182bf47145d4df56d2/crates/rf-core/src/filediff.rs) 回傳文字差異行或二進位第一個不同位置，由 Qt 顯示。這能新增功能，先保留現有雜湊與檔案寫入流程。工作執行緒處理，取消後丟棄過期結果。
3. 依 [Linux 能力](linux.md) 與 [應用流程](app.md) 評估搜尋與轉檔。先驗證取消、符號連結與同名檔處理，再考慮替換現有操作。

## 驗證範圍

Graphify 0.9.137 在 map 執行 graphify update .，包含外掛及 rf-app、rf-linux、rf-core、rf-archive、rf-player、rf-convert。488 個檔案中 11 個未抽出符號。[圖表](map/graphify-out/graph.html) 與 [統計](map/graphify-out/GRAPH_REPORT.md) 共 24,945 節點、62,393 條抽取關係及 4,423 條推論關係。推論無法證明執行路徑。graphify explain diff_lines 定位至第 76 行。

以 rustc --edition=2024 --test 單獨編譯 filediff.rs，18 項測試通過。尚未建立 Rust 與 Qt 的呼叫介面，未測整體效能。

> 註：本目錄只保留分析文件與 Graphify 產生的圖表、統計；上游原始碼複本、Graphify 快取與測試執行檔未納入版控，行號對應[上游 commit](https://github.com/gelenmedya/rustyfiles/tree/2b7940947639e814be8354182bf47145d4df56d2)。
