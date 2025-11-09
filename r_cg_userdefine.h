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
 * File Name    : r_cg_userdefine.h
 * Version      : CodeGenerator for RL78/G12 V2.04.07.02 [17 Nov 2023]
 * Device(s)    : R5F1026A
 * Tool-Chain   : CCRL
 * Description  : This file includes user definition.
 * Creation Date: 2025/10/28
 ***********************************************************************************************************************/

#ifndef _USER_DEF_H
#define _USER_DEF_H

/***********************************************************************************************************************
User definitions
***********************************************************************************************************************/

/* Start user code for function. Do not edit comment generated here */
#include "stdlib.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "at_parser.h"

// Here is the global marco
#define WDT
#define LOW 0
#define HIGH 1

#define INPUT 1
#define OUTPUT 0

#define _off 0
#define _on 1

#define PIN_MODE_AS_INPUT 1
#define PIN_MODE_AS_OUTPUT 0
// Here is the global marco
// Here is the GPIO PORT NAME
#define OUT1 P4_bit.no2 // OUTPUT1
#define OUT2 P4_bit.no1 // OUTPUT2
#define IN1 P13_bit.no7 // INTPUT1
#define IN2 P12_bit.no2 // INTPUT2
#define IN3 P12_bit.no1 // INTPUT3
#define IN4 P1_bit.no0  // INTPUT4
#define IN5 P1_bit.no3  // INTPUT5
#define IN6 P1_bit.no4  // INTPUT6

#define DEBOUNCE_MS 50

#define INPUT_BITS 6 // ?��? 6 路�??��? 6
#define LSB_IS_IN 1  // 1: LSB -> IN, 0: MSB -> IN

#define OUTPUT_BITS 2 // ?��??�改??4 ??8
#define LSB_IS_OUT 1  // 1: LSB -> OUT, 0: MSB -> OUT

#define DEFAULT_RPT_MS 0
#define DEFAULT_URC_EN 1

#define UART_MESSAGE_BUFFER_SIZE 256

// log level
enum log_level_types
{
  LOG_LEVEL_DEBUG = 0,
  LOG_LEVEL_INFO,
  LOG_LEVEL_WARNING,
  LOG_LEVEL_ERROR,
  LOG_LEVEL_NONE
};

enum send_message_types
{
  MESSAGE_LOG_DEBUG = 0,
  MESSAGE_LOG_INFO,
  MESSAGE_LOG_WARNING,
  MESSAGE_LOG_ERROR,
  MESSAGE_AT_COMMAND_RESPONSE,
  MESSAGE_PERIODIC_MESSAGE
};
extern bool uart0_receive_end;
extern bool timer_ms_event;
extern uint8_t receive_buffer[128];

typedef struct
{
  uint16_t rpt_ms; // 心跳?�報?��?�?=?��?
  uint8_t urc_en;  // 1=輸入變�??��?上報
  uint8_t debounce_ms;
  uint8_t out_state; // ?��?輸出（bit0=OUT1, bit1=OUT2�?
} at_config_t;

extern at_config_t global_cfg;

extern enum log_level_types system_log_level;
void log_message(enum log_level_types log_level, const char *message);

void convert_io_state_str(uint8_t state, uint8_t bits, char *rst, bool LSB);
void GPIO_GetInputsCount(int index, uint32_t *count);
void GPIO_ResetInputsCount(int index);

void uart_sent_input_state(enum send_message_types message_type, const uint8_t state);
void uart_sent_at_command_response(enum send_message_types message_type, const char *message);
void start_periodic_report_input_state(void);

uint32_t millis(void);

void delay_ms(uint16_t ms);

void uart_tx_init(void);

uint8_t GPIO_GetInputs(void);  // bit0=IN1 ... bit5=IN6
uint8_t GPIO_GetOutputs(void); // bit0=OUT1, bit1=OUT2
void GPIO_SetOutputs(uint8_t mask, uint8_t value);
void uart0_tx_check_and_start(void);

void GPIO_GetInputsCount(int index, uint32_t *count);
void GPIO_ResetAllInputsCount(void);
void GPIO_ResetInputsCount(int index);
/* End user code. Do not edit comment generated here */
#endif
