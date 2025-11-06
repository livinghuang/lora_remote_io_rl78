#ifndef AT_PARSER_H
#define AT_PARSER_H

#include <stdint.h>
#include "r_cg_userdefine.h"

// === 可調參數 ===
#define AT_RX_LINE_MAX 96  // 單行 AT 指令最大長度（含結尾 0，不含 CRLF）
#define AT_TX_LINE_MAX 128 // 送出一行的最大長度（含 CRLF）
#define AT_ALLOW_LOWER 1   // 允許小寫指令（自動轉大寫）

// === 解析器 API ===
void AT_Init(void);
void AT_Task_1ms(void); // 可選：心跳/URC 節拍（每 1ms 呼叫一次）
void AT_SetVersion(const char *model, const char *fw);
void at_parse_line(char *line);
// 立即發送一次輸入狀態 URC（外部事件也可呼叫）
void AT_SendIN_URC(void);

#endif // AT_PARSER_H
