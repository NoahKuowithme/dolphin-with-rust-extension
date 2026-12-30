# RustyFiles 的 Linux 操作路徑

下列路徑相對於 `src/crates/`，未標 crate 時從 `rf-app/src/` 起算。僅核對原始碼。Linux 會將 `rf_linux` 命名為 `rf_win`（lib.rs:3–4），介面使用 GPUI（rf-app/Cargo.toml:34–35）。

| 操作 | 追蹤結果 | Dolphin 建議 |
|---|---|---|
| 分頁 | workspace.rs:3744–3756 依使用者是否明確要求新分頁、設定及位置，選擇重用或建立檢視。 | 沿用 Dolphin 分頁，保留使用者明確要求的新分頁。 |
| 空白鍵 | workspace.rs:4482–4488 忽略長按重複事件，4516–4531 可送兩檔比較給 DirectLook。look/ipc.rs:161–177 處理跨程序傳訊。 | 沿用 Qt 浮層，兩檔比較可在浮層並排呈現，避開啟動 DirectLook。 |
| 音樂封面 | look/viewers/video.rs:599–611 請求 400 像素圖片。rf-linux/src/platform.rs:5641 轉交 thumbnails.rs:343–361，依賴快取、圖片解碼或系統縮圖器。 | 這條路徑無法保證取到內嵌封面。建議以含內嵌圖、無縮圖快取的音檔測試 Qt 預覽。 |
| 本機貼上 | ops.rs:1090 交給 status_center.rs:1020。1376–1380 分快複製和一般路徑，但 rf-linux/src/platform.rs:1280–1281、1774–1775 均呼叫 rf-linux/src/ops.rs:228 的 transfer。 | 保留 KIO。切換這兩條 Rust 路徑沒有換引擎。 |
| 轉檔 | convert_documents.rs:121 呼叫 rf-convert/src/doc.rs:206 的 convert_document_file。convert_audio.rs:109 呼叫的 Linux 函式在 rf-linux/src/stubs.rs:1830–1839 直接回傳未實作。 | 優先獨立驗證文件轉檔，音訊須另選後端。 |

建議第一個 Rust 試驗只接文件轉檔，讓 Qt 負責選檔和顯示結果。尚未編譯或驗證輸出格式。
