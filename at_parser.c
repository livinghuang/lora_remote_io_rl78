#include "at_parser.h"
#include "r_cg_userdefine.h"

// ===== 內部靜態狀態 =====
static const char *g_model = "SQIO6I2O";
static const char *g_fw = "1.0.0";
// ===== UART 送出一行  "text\r\n" =====
static void at_puts(const char *s)
{
  uart_sent_at_command_response(MESSAGE_AT_COMMAND_RESPONSE, s);
  uart0_tx_check_and_start();
}

// --- 小工具：十進位字串轉整數（成功=1/失敗=0），忽略前後空白 ---

// 將 v 轉成十進位字串寫入 out（最長 5 位 + '\0'）
static void u16_to_dec(uint16_t v, char *out)
{
  if (v == 0)
  {
    out[0] = '0';
    out[1] = '\0';
    return;
  }
  char tmp[5];
  int i = 0;
  while (v && i < 5)
  {
    tmp[i++] = (char)('0' + (v % 10));
    v /= 10;
  }
  // 反轉到 out
  for (int j = 0; j < i; j++)
    out[j] = tmp[i - 1 - j];
  out[i] = '\0';
}

static int parse_u32_dec(const char *s, uint32_t *out)
{
  if (!s || !out)
    return 0;
  // ltrim
  while (*s == ' ' || *s == '\t')
    s++;
  if (*s == '\0')
    return 0;
  uint32_t v = 0;
  int any = 0;
  while (*s >= '0' && *s <= '9')
  {
    any = 1;
    v = v * 10u + (uint32_t)(*s - '0');
    s++;
  }
  // rtrim: 允許尾端空白
  while (*s == ' ' || *s == '\t')
    s++;
  if (*s != '\0')
    return 0; // 有非數字/非空白的尾巴 → 失敗
  if (!any)
    return 0;
  *out = v;
  return 1;
}

static void at_print_kv(const char *key, const char *value)
{
  char buf[64];
  size_t klen = strlen(key);
  size_t vlen = strlen(value);
  if (klen + vlen >= sizeof(buf))
    vlen = sizeof(buf) - klen - 1;
  memcpy(buf, key, klen);
  memcpy(buf + klen, value, vlen);
  buf[klen + vlen] = '\0';
  at_puts(buf);
}

static void at_ok(void)
{
  at_puts("OK");
}
static void at_error_simple(void) { at_puts("ERROR"); }
static void at_cme(int code)
{
  char num[6]; // 存放數字（最多5位 + '\0'）
  char buf[24];
  const char *prefix = "+CME ERROR:";
  size_t prefix_len = strlen(prefix);

  // 將 code 轉成字串
  u16_to_dec((uint16_t)code, num);

  // 拼接 "+CME ERROR:" + 數字
  memcpy(buf, prefix, prefix_len);
  memcpy(buf + prefix_len, num, strlen(num));
  buf[prefix_len + strlen(num)] = '\0';

  at_puts(buf);
}

// ===== 工具：去空白 =====
// static char *ltrim(char *p)
// {
//   while (*p && isspace((unsigned char)*p))
//     p++;
//   return p;
// }
// static void rtrim(char *p)
// {
//   size_t n = strlen(p);
//   while (n && isspace((unsigned char)p[n - 1]))
//     p[--n] = '\0';
// }

// ===== 內部：回報 IN 行 =====
// static void at_print_in_line(uint8_t in)
// {
//   char fmtbuf[16];
//   convert_io_state_str(in, INPUT_BITS, fmtbuf, LSB_IS_IN);
//   at_print_kv("+IN: ", fmtbuf);
// }

static void at_print_out_line(uint8_t out)
{
  char fmtbuf[16];
  convert_io_state_str(out, OUTPUT_BITS, fmtbuf, LSB_IS_OUT);
  at_print_kv("+OUT: ", fmtbuf);
}

// ===== 指令處理 =====
static void cmd_AT(void)
{
  at_ok();
}

static void cmd_ATI(char *arg)
{
  (void)arg;
  at_print_kv("+MCU: ", "RL78/G12");
  at_print_kv("+MODEL: ", g_model);
  at_print_kv("+FW: ", g_fw);
  at_ok();
}

static void cmd_GMR(char *arg)
{
  (void)arg;
  at_print_kv("+GMR: ", g_fw);
  at_ok();
}

/*
AT+PING=?      查詢 PING 功能
回應：
> +PING: NNN
>　OK

AT+PING=[n]
回應：
> +PONG:n+1
> OK
*/
static void cmd_PING(char *arg)
{
  static uint32_t v = 0;
  // 無參數或問號 => 查詢輸入狀態
  if (!arg || arg[0] == '\0' || arg[0] == '?' || (arg[0] == '=' && arg[1] == '?'))
  {
    char num[6];
    u16_to_dec((uint16_t)v, num);
    at_print_kv("+PING: ", num);
    at_ok();
    return;
  }

  // 參數路徑
  if (arg[0] == '=')
  {
    const char *p = arg + 1; // 指到 "xxx"
                             // 允許大小寫混用的話，上層已轉大寫；這裡固定比對大寫字串
    if (!parse_u32_dec(p, &v))
    {
      at_cme(1);
      return;
    } // 格式錯

    // 規則：0=關閉；或 1..10000
    if (v != 0u && (v < 1u || v > 10000u)) // 超出允許範圍
    {
      at_cme(1);
      return;
    }

    char num[6];
    u16_to_dec((uint16_t)(v + 1u), num);

    at_print_kv("+PONG:", num);
    at_ok();
    return;
  }
  // 語法不支援
  at_cme(2);
}

/*
AT+IN=?      查詢輸入狀態
回應：+IN: HLLHHL
AT+IN= [INTERVAL]  example: AT+IN=100     連續輸出INPUT狀態變化, 100ms間隔(0=關) , 100..10000 最多 5 位
回應：OK
*/
// 小工具：大小寫已在外層轉換；這裡做前綴比對
static int starts_with(const char *s, const char *pre)
{
  while (*pre)
  {
    if (*s++ != *pre++)
      return 0;
  }
  return 1;
}

static void cmd_IN(char *arg)
{
  // 無參數或問號 => 查詢輸入狀態
  if (!arg || arg[0] == '\0' || arg[0] == '?' || (arg[0] == '=' && arg[1] == '?'))
  {
    char state_str[INPUT_BITS + 1]; // 含 '\0'
    convert_io_state_str(GPIO_GetInputs(), INPUT_BITS, state_str, LSB_IS_IN);
    at_print_kv("+IN: ", state_str);
    at_ok();
    return;
  }

  // 參數路徑
  if (arg[0] == '=')
  {
    const char *p = arg + 1; // 指到 "xxx"
                             // 允許大小寫混用的話，上層已轉大寫；這裡固定比對大寫字串
    uint32_t v = 0;
    if (!parse_u32_dec(p, &v))
    {
      at_cme(1);
      return;
    } // 格式錯

    // 規則：0=關閉；或 100..10000 ms
    if (v != 0u && (v < 100u || v > 10000u)) // 超出允許範圍
    {
      at_cme(1);
      return;
    }

    global_cfg.rpt_ms = (uint16_t)v;
    at_ok();
    return;
  }
  // 語法不支援
  at_cme(2);
}

/*
AT+DBNC=?      查詢輸入去抖動時間
回應：+DBNC: NNN
AT+DBNC= NNN  example: AT+DBNC=50     設定輸入去抖動時間 (0..255 ms)
回應：OK
*/
static void cmd_DBNC(char *arg)
{
  uint32_t v = global_cfg.debounce_ms;
  // 無參數或問號 => 查詢輸入狀態
  if (!arg || arg[0] == '\0' || arg[0] == '?' || (arg[0] == '=' && arg[1] == '?'))
  {
    char num[6];
    u16_to_dec((uint16_t)v, num);
    at_print_kv("+DBNC: ", num);
    at_ok();
    return;
  }

  // 參數路徑
  if (arg[0] == '=')
  {
    const char *p = arg + 1; // 指到 "xxx"
                             // 允許大小寫混用的話，上層已轉大寫；這裡固定比對大寫字串
    if (!parse_u32_dec(p, &v))
    {
      at_cme(1);
      return;
    } // 格式錯

    // 規則：0=關閉；或 10..100
    if (v != 0u && (v < 10u || v > 100u)) // 超出允許範圍
    {
      at_cme(1);
      return;
    }

    global_cfg.debounce_ms = (uint8_t)v;
    at_ok();
    return;
  }
  // 語法不支援
  at_cme(2);
}
/*
AT+GINC=[index]      查詢輸入狀態計數
回應：
+GINC: index,NNNNNNNN
OK
*/
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// 簡易的 u32 -> 十進位，不用 stdio
static size_t u32_to_dec(uint32_t v, char *out)
{
  char tmp[10]; // uint32 最大 4294967295 （10 位）
  size_t n = 0;
  if (v == 0)
  {
    out[0] = '0';
    return 1;
  }
  while (v > 0)
  {
    tmp[n++] = (char)('0' + (v % 10u));
    v /= 10u;
  }
  // 反轉
  for (size_t i = 0; i < n; i++)
    out[i] = tmp[n - 1 - i];
  return n;
}

// 左側零補齊，最少 width 位，若實際位數更長就不截斷
static size_t u32_to_dec_pad(uint32_t v, char *out, size_t width)
{
  char tmp[10];
  size_t n = u32_to_dec(v, tmp);
  size_t idx = 0;
  if (n < width)
  {
    size_t z = width - n;
    for (size_t i = 0; i < z; i++)
      out[idx++] = '0';
  }
  for (size_t i = 0; i < n; i++)
    out[idx++] = tmp[i];
  return idx;
}

static void cmd_GINC(char *arg)
{
  // 基本語法：必須是 "=<index>"
  if (!arg || arg[0] != '=')
  {
    at_cme(2);
    return;
  }

  // 解析 index（1..8）
  uint32_t v = 0;
  const char *p = arg + 1;
  if (!parse_u32_dec(p, &v) || v < 1u || v > 8u)
  {
    at_cme(1);
    return;
  }

  // 讀取計數（單工環境，直接讀即可）
  uint32_t count = 0;
  GPIO_GetInputsCount((uint8_t)(v - 1u), &count);

  // 構造輸出："+GINC: " + index + "," + count(零補 8 碼)
  char buf[40];
  size_t pos = 0;

  const char prefix[] = "+GINC: ";
  for (size_t i = 0; i < sizeof(prefix) - 1; i++)
    buf[pos++] = prefix[i];

  pos += u32_to_dec((uint32_t)v, &buf[pos]); // index
  buf[pos++] = ',';
  pos += u32_to_dec_pad(count, &buf[pos], 8); // NNNNNNNN（至少 8 碼）
  buf[pos] = '\0';

  at_puts(buf);
  at_ok();
}

/*
AT+RINC=[index]      重置單一輸入的計數器
回應：
+RINC: reset <index> counter to 0
OK
*/

#include <stdint.h>
#include <stdbool.h>

static void cmd_RINC(char *arg)
{
  // 語法必須 "=<index>"
  if (!arg || arg[0] != '=')
  {
    at_cme(2);
    return;
  }

  // 解析 index：0..8
  uint32_t v = 0;
  const char *p = arg + 1;
  if (!parse_u32_dec(p, &v) || v > 8u)
  {
    at_cme(1);
    return;
  }

  if (v == 0u)
  {
    // 重置全部
    GPIO_ResetAllInputsCount();
    at_puts("+RINC: reset all counters to 0");
    at_ok();
    return;
  }

  // 執行重置（index 改為 0-based）
  GPIO_ResetInputsCount((uint8_t)(v - 1u));

  // 手動組回覆，避免回顯原始輸入字串
  char buf[40];
  size_t pos = 0;

  const char pre[] = "+RINC: reset ";
  for (size_t i = 0; i < sizeof(pre) - 1; i++)
    buf[pos++] = pre[i];

  pos += u32_to_dec(v, &buf[pos]); // 用「解析後的 index 值」回顯
  const char suf[] = " counter to 0";
  for (size_t i = 0; i < sizeof(suf) - 1; i++)
    buf[pos++] = suf[i];

  buf[pos] = '\0';

  at_puts(buf);
  at_ok();
}

/*
AT+OUT=?     查詢輸出狀態
回應：+OUT: HHHHHHHH
AT+OUT= LLLLLLLL    設定輸出狀態 (LEFT to RIGHT: OUT1, OUT2... OUT6), 忽略多餘位元
回應：OK
*/

static void cmd_OUT(char *arg)
{
  // 查詢：AT+OUT? 或 AT+OUT=?
  if (!arg || arg[0] == '\0' || arg[0] == '?' || (arg[0] == '=' && arg[1] == '?'))
  {
    at_print_out_line(GPIO_GetOutputs());
    at_ok();
    return;
  }

  if (arg[0] == '=')
  {
    const char *p = arg + 1;
    uint8_t val = 0, mask = 0;

    for (size_t i = 0; i < 8 && p[i] != '\0'; i++)
    {
      char c = p[i] & ~0x20; // to upper: 'h'->'H', 'l'->'L'
      if (c == 'H')
      {
        val |= (1u << i);
        mask |= (1u << i);
      }
      else if (c == 'L')
      {
        // val bit remains 0
        mask |= (1u << i);
      }
      // else skip non-H/L chars
    }

    GPIO_SetOutputs(mask, val);
    at_print_out_line(GPIO_GetOutputs());
    at_ok();
    return;
  }

  at_cme(2); // 不支援的語法
}

// ===== 命令表 =====
typedef void (*cmd_handler_t)(char *arg);
typedef struct
{
  const char *name;
  cmd_handler_t fn;
} cmd_t;
static const cmd_t g_cmds[] = {
    {"AT", cmd_AT},        // at basic
    {"ATI", cmd_ATI},      // at info
    {"AT+GMR", cmd_GMR},   // at firmware version
    {"AT+PING", cmd_PING}, // at ping pong
    {"AT+IN", cmd_IN},     // at get/set input state
    {"AT+OUT", cmd_OUT},   // at get/set output state
    {"AT+DBNC", cmd_DBNC}, // at get/set input port debounce state
    {"AT+GINC", cmd_GINC}, // at get input port count
    {"AT+RINC", cmd_RINC}, // at reset input port count
};

void AT_SetVersion(const char *model, const char *fw)
{
  if (model)
    g_model = model;
  if (fw)
    g_fw = fw;
}

// ===== 解析一行 =====
void at_parse_line(char *line)
{
  // 去空白與 CRLF
  char *p = &receive_buffer[0];
  for (char *q = p; *q; ++q)
  {
    *q = (char)toupper((unsigned char)*q);
  }
  if (*p == '\0')
  {
    at_error_simple();
    return;
  }

  // 找到命令名 + 參數
  // 例： "AT+OUT=3,1" -> name="AT+OUT", arg="=3,1"
  char *arg = p;
  while (*arg && *arg != '=' && *arg != '?')
    arg++;
  char saved = *arg;
  *arg = '\0'; // 暫時終止，得到命令名
  char *name = p;

  // 組裝「完整命令名」：若是 '?' 則 name 不含 '?'
  // 我們將 '?' 留在 arg 內給各 handler 判斷
  // 查表
  for (size_t i = 0; i < sizeof(g_cmds) / sizeof(g_cmds[0]); i++)
  {
    if (strcmp(name, g_cmds[i].name) == 0)
    {
      // 還原 arg 起點
      *arg = saved;
      g_cmds[i].fn(arg); // 交給對應處理器
      return;
    }
  }
  at_cme(2); // 不支援
}

// ===== 公開 API =====
void AT_Init(void)
{
  // last_in = GPIO_GetInputs();
  // t_last_hb = millis();
}