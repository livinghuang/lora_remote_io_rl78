好的！下面給你一套**精簡、好實作、相容常見習慣**的 AT 指令設計，專門針對你的 I/O 擴展（6~8 路輸入 + 2 路輸出）、UART、與既有心跳/去抖架構。

# AT 指令風格（總則）

* **格式**：`AT` 前綴，**大/小寫不敏感**，以 **CRLF (`\r\n`)** 結尾。
* **三種型別**：查詢 `?`、設定 `=...`、測試 `=?`（回應允許值）。
* **回應**：

  * 成功：必要的資訊行（`+TAG: ...`）後接 `OK`。
  * 失敗：`+CME ERROR:<code>`（或簡化 `ERROR`）。
* **字串不含空白**；數字十進位；位元用 `0/1` 或十六進位（0x..）。
* **非請求上報（URC）**：輸入狀態變化時可主動回報（可開關）。

---

# 指令一覽

## 1) 基礎

* `AT` → `OK`（連線測試）
* `ATI` → `+MODEL: SQIO6I2O`、`+MCU: RL78/G12`、`+FW: 1.0.0` … 然後 `OK`
* `AT+GMR`（版本）→ `+GMR: 1.0.0` → `OK`
* `AT+PING` → `+PONG:<ms>`（處理延遲/uptime 低 16 位）→ `OK`
* `AT+RST`（重啟）→ `OK`（可延遲 100ms 後看門狗重啟）

## 2) I/O 狀態

* `AT+IN?` （讀輸入）

  * `+IN: LLLLHLHH`（或 `+IN: 0b101011` / `+IN: 0x2B` 依格式設定）
  * `OK`
* `AT+OUT?`（讀輸出）

  * `+OUT: 0b10`（bit0=OUT1, bit1=OUT2）→ `OK`
* `AT+OUT=<mask>,<value>`（設輸出）

  * 例：`AT+OUT=0b11,0b01`（同時控 OUT1/2，OUT1=1、OUT2=0）→ `OK`
  * 例：`AT+OUT=1,1`（只控 OUT1=1）→ `OK`

> **位元約定（建議）**：LSB 對應 IN1/OUT1。`mask` 指要改的位；`value` 是目標值。

## 3) 報表/心跳/去抖

* `AT+RPT?` → `+RPT:<ms>` → `OK`（心跳週期，0=關）
* `AT+RPT=<ms>`（設定 0/200/500/1000…）
* `AT+URC?` → `+URC:1`/`0`（是否**邊沿事件**即時上報）→ `OK`
* `AT+URC=<0|1>`
* `AT+DBNC?` → `+DBNC:<ms>`（去抖時間）→ `OK`
* `AT+DBNC=<ms>`（建議 20~50ms）

## 4) 格式 / 日誌

* `AT+FMT?` → `+FMT:HL` 或 `BIT` 或 `HEX` → `OK`

  * `HL`：`LLLLHLHH`
  * `BIT`：`0b101011`
  * `HEX`：`0x2B`
* `AT+LOG?` → `+LOG:<level>`（0=DBG,1=INF,2=WRN,3=ERR）→ `OK`
* `AT+LOG=<0..3>`

## 5) 一次性回報（立即）

* `AT+REPORT=IN` → 立刻回 `+IN: ...` → `OK`
* `AT+REPORT=ALL` → 順序回：`+IN: ...`、`+OUT: ...` → `OK`

## 6) 儲存/預設

* `AT+SAVE`（存入資料快閃）→ `OK`
* `AT+DEFAULT`（恢復預設：RPT=500、URC=1、DBNC=20、FMT=HL、LOG=1）→ `OK`

---

# 非請求上報（URC）格式（輸入變化時）

* 開啟 `AT+URC=1` 後，輸入去抖後**確定變化**就主動上報：

  * `+IN: LLLHHLHH`（或依 FMT）後**不**跟 `OK`。
  * 輸入變化與心跳並存；加 **最小間隔**（如 50ms）避免風暴。

---

# 例子（交互）

**讀輸入與輸出**

```
> AT+IN?
< +IN: LLLLHLHH
< OK

> AT+OUT?
< +OUT: 0b10
< OK
```

**設定輸出（OUT1=1, OUT2=0）**

```
> AT+OUT=0b11,0b01
< OK
```

**設定心跳 500ms、開 URC、去抖 20ms**

```
> AT+RPT=500
< OK
> AT+URC=1
< OK
> AT+DBNC=20
< OK
```

**變化時自動上報（URC）**

```
< +IN: LLLHHLHH    // 無需命令即出現
```

**切換輸入格式**

```
> AT+FMT=HEX
< OK
> AT+IN?
< +IN: 0x2B
< OK
```

---

# 解析與實作要點（MCU 端）

1. **接收**：用 `\r\n` 作為一條指令結束；環形緩衝收 byte，遇 `\n` 解析。
2. **Token**：`AT+CMD=...` 切 `+`、`=`、`,`；整數用 `strtol`。
3. **輸出**：每個資訊行用 `\r\n`，最後印 `OK\r\n` 或 `+CME ERROR:<code>\r\n`。
4. **長度/上限**：建議單行 ≤ 64B；所有緩衝要做上限檢查。
5. **狀態回報**：心跳用 `millis()` 節拍；URC 需最小間隔 `MIN_GAP_MS`；去抖 `DEBOUNCE_MS`。

---

# 錯誤碼（範例）

* `+CME ERROR:1` 參數錯誤（範圍/格式）
* `+CME ERROR:2` 指令不支援
* `+CME ERROR:3` 忙碌/資源不足
* `+CME ERROR:4` 內部錯誤

---

# 建議的最小必做清單

* `AT` / `ATI` / `AT+GMR` / `AT+PING`
* `AT+IN?` / `AT+OUT?` / `AT+OUT=<mask>,<value>`
* `AT+RPT?`/`=x`、`AT+URC?`/`=x`、`AT+DBNC?`/`=x`
* `AT+FMT?`/`=HL|BIT|HEX`
* `AT+SAVE` / `AT+DEFAULT`

這樣既能滿足日常診斷與遠端控制，也容易在你現有的 `{payload}\n`／`log_message()` 框架中落地。如果你要，我可以把**指令解析器（C 檔）**直接整合進你現在的 Canvas 專案骨架，附上**測試用 Arduino 腳本**。
