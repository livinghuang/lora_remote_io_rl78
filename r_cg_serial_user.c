/***********************************************************************************************************************
 * DISCLAIMER
 * This software is supplied by Renesas Electronics Corporation and is only intended for use with Renesas products.
 * No other uses are authorized. This software is owned by Renesas Electronics Corporation and is protected under all
 * applicable laws, including copyright laws.
 * THIS SOFTWARE IS PROVIDED "AS IS" AND RENESAS MAKES NO WARRANTIES REGARDING THIS SOFTWARE, WHETHER EXPRESS, IMPLIED
 * OR STATUTORY, INCLUDING BUT NOT LIMITED TO WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 * NON-INFRINGEMENT.  ALL SUCH WARRANTIES ARE EXPRESSLY DISCLAIMED.TO THE MAXIMUM EXTENT PERMITTED NOT PROHIBITED BY
 * LAW, NEITHER RENESAS ELECTRONICS CORPORATION NOR ANY OF ITS AFFILIATED COMPANIES SHALL BE LIABLE FOR ANY DIRECT,
 * INDIRECT, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES FOR ANY REASON RELATED TO THIS SOFTWARE, EVEN IF RENESAS OR
 * ITS AFFILIATES HAVE BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.
 * Renesas reserves the right, without notice, to make changes to this software and to discontinue the availability
 * of this software. By using this software, you agree to the additional terms and conditions found by accessing the
 * following link:
 * http://www.renesas.com/disclaimer
 *
 * Copyright (C) 2011, 2023 Renesas Electronics Corporation. All rights reserved.
 ***********************************************************************************************************************/

/***********************************************************************************************************************
 * File Name    : r_cg_serial_user.c
 * Version      : CodeGenerator for RL78/G12 V2.04.07.02 [17 Nov 2023]
 * Device(s)    : R5F1026A
 * Tool-Chain   : CCRL
 * Description  : This file implements device driver for Serial module.
 * Creation Date: 2025/10/24
 ***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "r_cg_macrodriver.h"
#include "r_cg_serial.h"
/* Start user code for include. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
#include "r_cg_userdefine.h"

/***********************************************************************************************************************
Pragma directive
***********************************************************************************************************************/
#pragma interrupt r_uart0_interrupt_send(vect = INTST0)
// #pragma interrupt r_uart0_interrupt_receive(vect = INTSR0)
/* Start user code for pragma. Do not edit comment generated here */
#pragma interrupt uart0_interrupt_receive(vect = INTSR0)
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
Global variables and functions
***********************************************************************************************************************/
extern volatile uint8_t *gp_uart0_tx_address; /* uart0 send buffer address */
extern volatile uint16_t g_uart0_tx_count;    /* uart0 send data number */
extern volatile uint8_t *gp_uart0_rx_address; /* uart0 receive buffer address */
extern volatile uint16_t g_uart0_rx_count;    /* uart0 receive data number */
extern volatile uint16_t g_uart0_rx_length;   /* uart0 receive data length */
/* Start user code for global. Do not edit comment generated here */
uint8_t g_uart0_send_busy = 0;
bool uart0_receive_end = false;
void uart0_callback_sendend(void);
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
 * Function Name: r_uart0_interrupt_receive
 * Description  : This function is INTSR0 interrupt service routine.
 * Arguments    : None
 * Return Value : None
 ***********************************************************************************************************************/
static void __near r_uart0_interrupt_receive(void)
{
    volatile uint8_t rx_data;
    volatile uint8_t err_type;

    err_type = (uint8_t)(SSR01 & 0x0007U);
    SIR01 = (uint16_t)err_type;

    if (err_type != 0U)
    {
        r_uart0_callback_error(err_type);
    }

    rx_data = RXD0;

    if (g_uart0_rx_length > g_uart0_rx_count)
    {
        *gp_uart0_rx_address = rx_data;
        gp_uart0_rx_address++;
        g_uart0_rx_count++;

        if (g_uart0_rx_length == g_uart0_rx_count)
        {
            r_uart0_callback_receiveend();
        }
    }
    else
    {
        r_uart0_callback_softwareoverrun(rx_data);
    }
}

/***********************************************************************************************************************
 * Function Name: r_uart0_interrupt_send
 * Description  : This function is INTST0 interrupt service routine.
 * Arguments    : None
 * Return Value : None
 ***********************************************************************************************************************/
static void __near r_uart0_interrupt_send(void)
{
    if (g_uart0_tx_count > 0U)
    {
        TXD0 = *gp_uart0_tx_address;
        gp_uart0_tx_address++;
        g_uart0_tx_count--;
    }
    else
    {
        r_uart0_callback_sendend();
    }
}

/***********************************************************************************************************************
 * Function Name: r_uart0_callback_receiveend
 * Description  : This function is a callback function when UART0 finishes reception.
 * Arguments    : None
 * Return Value : None
 ***********************************************************************************************************************/
static void r_uart0_callback_receiveend(void)
{
    /* Start user code. Do not edit comment generated here */
    uart0_receive_end = true;
    /* End user code. Do not edit comment generated here */
}

/***********************************************************************************************************************
 * Function Name: r_uart0_callback_softwareoverrun
 * Description  : This function is a callback function when UART0 receives an overflow data.
 * Arguments    : rx_data -
 *                    receive data
 * Return Value : None
 ***********************************************************************************************************************/
static void r_uart0_callback_softwareoverrun(uint16_t rx_data)
{
    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}

/***********************************************************************************************************************
 * Function Name: r_uart0_callback_sendend
 * Description  : This function is a callback function when UART0 finishes transmission.
 * Arguments    : None
 * Return Value : None
 ***********************************************************************************************************************/
static void r_uart0_callback_sendend(void)
{
    /* Start user code. Do not edit comment generated here */
    // g_uart0_send_busy = false;
    uart0_callback_sendend();
    /* End user code. Do not edit comment generated here */
}

/***********************************************************************************************************************
 * Function Name: r_uart0_callback_error
 * Description  : This function is a callback function when UART0 reception error occurs.
 * Arguments    : err_type -
 *                    error type value
 * Return Value : None
 ***********************************************************************************************************************/
static void r_uart0_callback_error(uint8_t err_type)
{
    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}

/* Start user code for adding. Do not edit comment generated here */
#include <string.h>
#include <stdint.h>

#define UART_MESSAGE_BUFFER_SIZE 256

// 假設這些是你的全域/模組內變數
static void __near uart0_interrupt_receive(void)
{
    uint8_t rx_data;
    uint16_t err_type;

    /* 讀/清錯誤旗標（OVF/PE/FE） */
    err_type = (uint16_t)(SSR01 & 0x0007U);
    SIR01 = err_type; /* 必須先寫 1 清旗標 */

    if (err_type != 0U)
    {
        /* 錯誤時先讀一次資料暫存器以清除狀態，避免卡住 */
        (void)RXD0;
        r_uart0_callback_error((uint8_t)err_type);
        return;
    }

    /* 正常收資料 */
    rx_data = RXD0;

    /* 可寫入容量：預留 1 byte 放 '\0' 作為 C 字串結尾 */
    if (g_uart0_rx_count < (g_uart0_rx_length - 1U))
    {
        /* 忽略 CR；以 LF 當行結束 */
        if (rx_data == '\r')
        {
            return; /* 不計數、不存入，等下一個字元 */
        }

        if (rx_data == '\n')
        {
            /* 行結束：補 '\0'，觸發回呼，重置指標計數準備下一行 */
            *gp_uart0_rx_address = '\0';
            r_uart0_callback_receiveend();

            /* 重置到本行起點（把位址指回去） */
            gp_uart0_rx_address -= g_uart0_rx_count;
            g_uart0_rx_count = 0U;
            return;
        }

        /* 一般字元：存入並前進 */
        *gp_uart0_rx_address++ = rx_data;
        g_uart0_rx_count++;

        /* 若剛好填滿 (剩下一格給 '\0')，視為一行結束 */
        if (g_uart0_rx_count == (g_uart0_rx_length - 1U))
        {
            *gp_uart0_rx_address = '\0';
            r_uart0_callback_receiveend();

            gp_uart0_rx_address -= g_uart0_rx_count;
            g_uart0_rx_count = 0U;
        }
    }
    else
    {
        /* 緩衝滿：通報軟體溢位並丟棄當前字元，重置以防持續滿狀態 */
        r_uart0_callback_softwareoverrun(rx_data);

        gp_uart0_rx_address -= g_uart0_rx_count;
        g_uart0_rx_count = 0U;
    }
}

// ===== UART0 TX Ring Buffer（非阻塞）=====
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define UART_TX_RING_SIZE 256 // 視流量調整（必須 >= 最大單包長度 + 富餘）

static volatile uint8_t tx_ring[UART_TX_RING_SIZE];
static volatile uint16_t tx_head = 0;
static volatile uint16_t tx_tail = 0;
static volatile bool tx_busy = false;
static volatile uint16_t tx_last_chunk = 0; /* ★ 新增：記錄本次送出的 chunk 長度 */

// 進入/離開臨界區（關中斷避免 head/tail 競爭）
static inline void enter_crit(void) { __DI(); }
static inline void exit_crit(void) { __EI(); }

// ring 可用空間
static uint16_t ring_free_nolock(void)
{
    uint16_t h = tx_head, t = tx_tail;
    return (uint16_t)((t + UART_TX_RING_SIZE - h - 1) % UART_TX_RING_SIZE);
}

// 寫入一個位元組到 ring（已在臨界區內）
static bool ring_put_byte_nolock(uint8_t b)
{
    uint16_t next = (uint16_t)((tx_head + 1) % UART_TX_RING_SIZE);
    if (next == tx_tail)
        return false; // full
    tx_ring[tx_head] = b;
    tx_head = next;
    return true;
}

// 從 ring 取一段連續區塊長度（避免跨界）——已在臨界區內
static uint16_t ring_contiguous_len_nolock(void)
{
    uint16_t h = tx_head, t = tx_tail;
    if (t == h)
        return 0;
    if (t < h)
        return (uint16_t)(h - t);
    // wrap：先送到尾端
    return (uint16_t)(UART_TX_RING_SIZE - t);
}

// 啟動一次非阻塞傳送（已在臨界區內）

static void uart_tx_kick_locked(void)
{
    if (tx_busy)
        return;

    uint16_t chunk = ring_contiguous_len_nolock();
    if (chunk == 0)
        return;

    tx_busy = true;
    tx_last_chunk = chunk; // ★ 記錄這次送出的長度
    R_UART0_Send((uint8_t *)&tx_ring[tx_tail], chunk);
}

// ===== 對外 API =====

// 初始化：在系統啟動時呼叫一次
void uart_tx_init(void)
{
    enter_crit();
    tx_head = tx_tail = 0;
    tx_busy = false;
    exit_crit();
}

// 佇列一個 {payload}\n frame（回傳 0=成功，非0=空間不足）
int uart_tx_enqueue_frame(const char *payload, uint16_t len)
{
    if (!payload)
        return -1;

    // 需要空間： '{' + payload(len) + '}' + '\n' = len + 3
    uint16_t need = (uint16_t)(len + 3);
    if (need >= UART_TX_RING_SIZE)
        return -2; // 單包過大

    enter_crit();
    uint16_t free = ring_free_nolock();
    if (free < need)
    {
        exit_crit();
        return -3;
    } // 空間不足

    // 寫入 framing 與資料
    (void)ring_put_byte_nolock('{');
    for (uint16_t i = 0; i < len; i++)
    {
        if (!ring_put_byte_nolock((uint8_t)payload[i]))
        {
            exit_crit();
            return -4;
        }
    }
    (void)ring_put_byte_nolock('}');
    (void)ring_put_byte_nolock('\n');

    // 若目前不忙，啟動一次送出
    uart_tx_kick_locked();
    exit_crit();
    return 0;
}

// Code Generator 的發送結束回呼：在這裡續送下一段
void uart0_callback_sendend(void)
{
    enter_crit();

    // 只用「已記錄」的長度來推進 tail（避免重複或錯位）
    if (tx_last_chunk)
    {
        tx_tail = (uint16_t)((tx_tail + tx_last_chunk) % UART_TX_RING_SIZE);
        tx_last_chunk = 0;
    }

    // 檢查是否還有資料，續送下一段
    uint16_t next = ring_contiguous_len_nolock();
    if (next)
    {
        tx_busy = true;
        tx_last_chunk = next; // ★ 再次記錄
        R_UART0_Send((uint8_t *)&tx_ring[tx_tail], next);
    }
    else
    {
        tx_busy = false;
    }

    exit_crit();
}

/**
 * @brief 檢查 UART 傳輸環狀緩衝區是否有資料，並在閒置時啟動傳輸。
 *
 * 這個函式應由：
 * 1. 每次成功寫入資料到環狀緩衝區後呼叫。
 * 2. 由定時器定期呼叫 (作為守衛機制)。
 */
void uart0_tx_check_and_start(void)
{
    enter_crit(); // 進入臨界區保護共享變數

    if (!tx_busy) // 只有在沒有傳輸在進行時才檢查
    {
        uint16_t next = ring_contiguous_len_nolock();

        if (next > 0)
        {
            // 啟動傳輸
            tx_busy = true;
            tx_last_chunk = next; // 記錄本次要傳送的長度
            R_UART0_Send((uint8_t *)&tx_ring[tx_tail], next);
        }
        // 如果 next == 0，表示緩衝區為空，tx_busy 保持 false
    }

    exit_crit(); // 離開臨界區
}

int uart_send_message(const char *message, size_t len)
{
    if (!message)
        return -1;
    size_t max_payload = UART_MESSAGE_BUFFER_SIZE - 3;
    if (len > max_payload)
        len = max_payload;
    return uart_tx_enqueue_frame(message, (uint16_t)len);
}

static const char *send_message_header(enum send_message_types message_type)
{
    switch (message_type)
    {
    case MESSAGE_LOG_DEBUG:
        return "[DEBUG] ";
    case MESSAGE_LOG_INFO:
        return "[INFO] ";
    case MESSAGE_LOG_WARNING:
        return "[WARN] ";
    case MESSAGE_LOG_ERROR:
        return "[ERROR] ";
    case MESSAGE_AT_COMMAND_RESPONSE:
        return "[AT] ";
    case MESSAGE_PERIODIC_MESSAGE:
        return "[PRDC] ";
    default:
        return "";
    }
}

// ---- 封裝：帶 header 的 log ----
void log_message(enum log_level_types log_level, const char *message)
{
    if (log_level < system_log_level)
        return;

    const char *hdr = NULL;
    switch (log_level)
    {
    case LOG_LEVEL_DEBUG:
        hdr = send_message_header(MESSAGE_LOG_DEBUG);
        break;
    case LOG_LEVEL_INFO:
        hdr = send_message_header(MESSAGE_LOG_INFO);
        break;
    case LOG_LEVEL_WARNING:
        hdr = send_message_header(MESSAGE_LOG_WARNING);
        break;
    case LOG_LEVEL_ERROR:
        hdr = send_message_header(MESSAGE_LOG_ERROR);
        break;
    default:
        hdr = "";
        break;
    }

    // 準備 payload： [HDR] + message
    static char payload[UART_MESSAGE_BUFFER_SIZE - 3]; // 預留 framing 的 3 bytes
    size_t hdr_len = strlen(hdr);
    size_t msg_len = strlen(message);

    // 可放的最大 payload 長度
    size_t cap = sizeof(payload);
    if (hdr_len > cap)
        hdr_len = cap;

    // 拷貝 header
    memcpy(payload, hdr, hdr_len);

    // 拷貝 message（受剩餘空間限制）
    size_t room = cap - hdr_len;
    if (msg_len > room)
        msg_len = room;
    memcpy(payload + hdr_len, message, msg_len);

    uart_send_message(payload, hdr_len + msg_len);
}

// 你先前已有：extern volatile uint8_t g_uart0_tx_busy; + UART0_WaitTxDone()
// 你先前已有：static void uart_send_message(const char *message, size_t len);
// 你先前已有：static const char* send_message_header(enum send_message_types t);

void uart_sent_input_state(enum send_message_types message_type, const uint8_t state)
{
    // framing 會再多 3 bytes：{ ... }\n
    // payload buffer 須 <= UART_MESSAGE_BUFFER_SIZE - 3
    static char payload[UART_MESSAGE_BUFFER_SIZE - 3];

    const char *hdr = send_message_header(message_type);
    if (hdr == NULL)
        hdr = "";

    const size_t hdr_len = strlen(hdr);

    // 產生 H/L 字串
    char state_str[INPUT_BITS + 1]; // 含 '\0'
    convert_io_state_str(state, INPUT_BITS, state_str, LSB_IS_IN);

    // 邊界檢查：HDR + 狀態字串（不含 '\0'）不能超過 payload 容量
    if (hdr_len + INPUT_BITS > sizeof(payload))
    {
        // 不應發生；若真發生就截斷
        size_t room = sizeof(payload);
        size_t copy_hdr = (hdr_len < room) ? hdr_len : room;
        memcpy(payload, hdr, copy_hdr);
        // 無空間放狀態字串就只送 header
        uart_send_message(payload, copy_hdr);
        return;
    }

    // 組 payload = [HDR] + [LLLLHLHH…]
    memcpy(payload, hdr, hdr_len);
    memcpy(payload + hdr_len, state_str, INPUT_BITS);

    // 送出（uart_send_message 會再包成 {payload}\n）
    uart_send_message(payload, hdr_len + INPUT_BITS);
}

void uart_sent_at_command_response(enum send_message_types message_type, const char *message)
{
    static char payload[UART_MESSAGE_BUFFER_SIZE - 3];

    const char *hdr = send_message_header(message_type);
    if (hdr == NULL)
        hdr = "";

    const size_t hdr_len = strlen(hdr);

    memcpy(payload, hdr, hdr_len);
    memcpy(payload + hdr_len, message, strlen(message));

    uart_send_message(payload, hdr_len + strlen(message));
}

/* End user code. Do not edit comment generated here */
