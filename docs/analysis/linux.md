# RustyFiles 在 Linux 的實作範圍

靜態核對，未編譯或操作檔案。下列行號以 `src/crates/rf-linux/src/` 為基準。`rf-app/src/lib.rs:3–4` 在 Linux 把 rf_linux 別名設為 rf_win，追呼叫時要看目標平台。

| 功能 | 證據與限制 |
|---|---|
| 搜尋 | `rf-app/src/folder_view.rs:4407` 呼叫 `search.rs:130–177`。可取消、分批回傳、限制筆數，使用 4–8 條工作執行緒。Everything 與自建索引介面回傳空值，見 `stubs.rs:595–602,717–742`。 |
| 複製與移動 | `platform.rs:1772–1775` 轉至 `ops.rs:228–255`，移動時排除已選父資料夾下的子項目。支援暫停、取消及重建符號連結，見 `ops.rs:52–57,113–119`。 |
| 目錄監看 | `platform.rs:5913–5919` 連至 `inotify.rs:34`，可回報異動名稱或要求重掃。 |
| 縮圖 | `platform.rs:5641–5647` 連至 `thumbnails.rs:343–361`，依序查快取、選內建解碼或系統縮圖程式。這段無法證明能讀音樂內嵌封面。 |
| 遠端 | `lib.rs:18–19` 引用 rf-win 的 SFTP 原始碼。`stubs.rs:1925–1946` 的遠端操作會分派至 SFTP，FTP 則回傳 Unsupported。 |
| 桌面整合 | `stubs.rs:614–615,688–696,711–713` 的 Explorer 攔截、玻璃效果設定與熱鍵處理器註冊為空函式。 |

建議先在 Dolphin 測試唯讀搜尋。對照隱藏檔、取消後殘留結果、筆數上限，再決定是否移植。檔案操作須區分取消與成功，因 `ops.rs:160–163` 以 `Ok(false)` 表示取消，而 `platform.rs:1275` 的 `.is_ok()` 會合併兩者。
