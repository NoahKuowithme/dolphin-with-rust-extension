# Dolphin 與 Rust 的整合界線

建議保留現有 Qt 外掛，先讓 Rust 接手本機檔案的 SHA-256 計算。這一步能同時覆蓋校驗、比對與重複檔案查找，並用原有測試核對結果。以下行號相對於 `dolphin-rustyfiles/`。

| 範圍 | 原始碼證據 | 決策與風險 |
|---|---|---|
| 載入 | `CMakeLists.txt:10–17`、`plugin.cpp:153–168`、`tools.h:9–25` | Qt 的 QGenericPlugin 直接呼叫 Dolphin 26.08.1 私有函式。保留版本檢查。升級後須重新核對函式與實際載入，改用 Rust 也無法消除這項相依。 |
| 選檔與預覽 | `tools.h:27–36`、`plugin.cpp:128–147`、`preview.cpp:131–140` | 選檔只傳本機路徑。焦點、空白鍵、圖片回傳與視窗生命週期留給 Qt。遠端網址目前被過濾。 |
| 背景運算 | `report.cpp:149,192,208,259`、`analysis.h:8–20` | 沿用 QtConcurrent 與 QFutureWatcher，在工作執行緒呼叫 Rust。Qt 容器和取消旗標由 C++ 持有。 |
| 計算 | `analysis.cpp:37–52,68–72,99–125` | 建議將 Rust 靜態庫連入外掛，透過 C ABI 傳路徑位元組與長度、取消查詢函式及呼叫端提供的 32 位元組輸出區。保留每 1 MiB 檢查取消及 C++ 的十六進位格式化。Rust panic 不可穿越介面，程序內崩潰會連帶關閉 Dolphin。 |

## 驗收順序

1. 先用 `test.cpp` 和 `CMakeLists.txt:18–23` 的 file-tools 測試建立基準。另比對空檔、跨區塊、中文路徑、無法讀取、中途取消、硬連結與符號連結。
2. 再核對 Dolphin 實際選取與預覽。現有測試目標沒有編入 plugin.cpp，不能證明桌面整合正常。
3. 若接著移植搜尋，需保留 `analysis.cpp:15–35,87–95` 的 Qt 大小寫折疊與 UTF-16 雙字元索引語意，並核對 `test.cpp:51–54,77`。

本頁為靜態分析。尚未編譯 Rust 介面或測量效能。
