這是一個基於 C 語言的 AT Command 解析器（`at_parser.c` 的內容），用於控制一個帶有 **6 個輸入 (Input)** 和 **2 個輸出 (Output)** 的 LORA 遠端 I/O 設備 (`SQIO6I2O`)。

-----

## 🚀 AT Command 總結 (AT Command Summary)

本設備（`SQIO6I2O`）支援以下 AT 指令集，用於查詢設備資訊、控制 I/O 狀態以及配置輸入去抖動等功能。

| 類別 | 指令 | 格式 | 說明 | 範例回應 |
| :--- | :--- | :--- | :--- | :--- |
| **通用** | `AT` | `AT` | 測試連線（基本握手）。 | `OK` |
| | `ATI` | `ATI` | 查詢設備和韌體資訊。 | `+MCU: RL78/G12`<br>`+FW: 1.0.0`<br>`OK` |
| | `AT+GMR` | `AT+GMR` | 查詢韌體版本。 | `+GMR: 1.0.0`<br>`OK` |
| | `AT+PING` | `AT+PING=[n]` | Ping 測試，回應 `n+1`。 | `AT+PING=100`<br>`+PONG:101`<br>`OK` |
| | `AT+PING?` | `AT+PING?` | 查詢上次設定的 PING 數值。 | `+PING: 100`<br>`OK` |
| **輸入 (IN)** | `AT+IN` | `AT+IN?` | 查詢當前全部 8 個輸入 (IN) 狀態。 (H: High/高電平, L: Low/低電平) | `+IN: HLLHHL`<br>`OK` |
| | `AT+IN` | `AT+IN=[ms]` | 設定輸入狀態**主動回報 (URC)** 間隔時間 (ms)。<br>範圍：`0` (關閉) 或 `100` \~ `10000` ms。 | `AT+IN=500`<br>`OK` |
| | `AT+DBNC` | `AT+DBNC?` | 查詢輸入去抖動 (Debounce) 時間 (ms)。 | `+DBNC: 50`<br>`OK` |
| | `AT+DBNC` | `AT+DBNC=[ms]` | 設定輸入去抖動時間 (ms)。<br>範圍：`0` (關閉) 或 `10` \~ `100` ms。 | `AT+DBNC=50`<br>`OK` |
| **輸入計數** | `AT+GINC` | `AT+GINC=<index>` | 查詢指定輸入的狀態計數。<br>`<index>` 範圍：**1 到 8**。 | `AT+GINC=1`<br>`+GINC: 1,00001234`<br>`OK` |
| | `AT+RINC` | `AT+RINC=<index>` | 重置指定輸入的計數器為 0。<br>`<index>` 範圍：**1 到 8**。 | `AT+RINC=1`<br>`+RINC: reset 1 counter to 0`<br>`OK` |
| **輸出 (OUT)** | `AT+OUT` | `AT+OUT?` | 查詢當前全部 8 個輸出 (OUT) 狀態。 | `+OUT: LHHLLLH`<br>`OK` |
| | `AT+OUT` | `AT+OUT=<state>` | 設定輸出狀態。<br>`<state>` 為 **8 位** HL 字串，**從左到右**對應 OUT1, OUT2, ...<br>(例如：`AT+OUT=LH` 只會設定 OUT1, OUT2) | `AT+OUT=HL`<br>`+OUT: HL`<br>`OK` |

### 錯誤代碼 (CME ERROR)

當指令格式或參數範圍錯誤時，設備將回應 `+CME ERROR:` 後接錯誤代碼：

| 錯誤代碼 | 說明 | 原始碼對應 |
| :--- | :--- | :--- |
| `+CME ERROR: 1` | **操作無效 (Invalid operation)**：參數超出允許範圍或格式錯誤。 | `at_cme(1)` |
| `+CME ERROR: 2` | **語法錯誤 (Syntax error)**：指令名稱不被支援，或使用了不支援的語法結構。 | `at_cme(2)` |