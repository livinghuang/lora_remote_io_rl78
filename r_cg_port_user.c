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
 * File Name    : r_cg_port_user.c
 * Version      : CodeGenerator for RL78/G12 V2.04.07.02 [17 Nov 2023]
 * Device(s)    : R5F1026A
 * Tool-Chain   : CCRL
 * Description  : This file implements device driver for PORT module.
 * Creation Date: 2025/10/28
 ***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "r_cg_macrodriver.h"
#include "r_cg_port.h"
/* Start user code for include. Do not edit comment generated here */
#include "r_cg_userdefine.h"
#include "r_cg_timer.h"
void GPIO_Init(void);
void GPIO_Task_1ms(void);
uint8_t GPIO_GetInputs(void);  // bit0=IN1 ... bit5=IN6
uint8_t GPIO_GetOutputs(void); // bit0=OUT1, bit1=OUT2
void GPIO_SetOutputs(uint8_t mask, uint8_t value);

/*debounce state*/
static uint8_t in_raw;       // input raw
static uint8_t in_stable;    // input stable
static uint8_t in_cnt[6];    // input count
static uint32_t in_count[6]; // input stable count

static uint8_t out_state; // 2-bit output

/* End user code. Do not edit comment generated here */
#include "r_cg_userdefine.h"

/***********************************************************************************************************************
Pragma directive
***********************************************************************************************************************/
/* Start user code for pragma. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
Global variables and functions
***********************************************************************************************************************/
/* Start user code for global. Do not edit comment generated here */
static inline uint8_t read_input_hw(void)
{
  uint8_t v = 0;
  if (IN1)
    v |= (1 << 0);
  if (IN2)
    v |= (1 << 1);
  if (IN3)
    v |= (1 << 2);
  if (IN4)
    v |= (1 << 3);
  if (IN5)
    v |= (1 << 4);
  if (IN6)
    v |= (1 << 5);
  return v;
}

static inline void write_output_hw(uint8_t st)
{
  // bit0=OUT1, bit1=OUT2
  if (st & (1 << 0))
  {
    OUT1 = 0;
  }
  else
  {
    OUT1 = 1;
  }
  if (st & (1 << 1))
  {
    OUT2 = 0;
  }
  else
  {
    OUT2 = 1;
  }
}

void GPIO_Init(void)
{
  // start timer task
  R_TAU0_Channel1_Start(); // debounce gpio

  // direction setting
  in_raw = read_input_hw();
  in_stable = in_raw;
  for (int i = 0; i < 6; i++)
  {
    in_cnt[i] = 0;
  }
  out_state = 0;
  write_output_hw(out_state);
}

void GPIO_Task_1ms(void)
{
  uint8_t v = read_input_hw();
  // debounce
  for (int i = 0; i < 6; i++)
  {
    uint8_t bit = (v >> i) & 1U;
    if (((in_stable >> i) & 1U) != bit)
    {
      if (++in_cnt[i] >= global_cfg.debounce_ms)
      {
        // stable
        if (bit)
        {
          in_stable |= (1U << i);
          in_count[i]++;
        }
        else
        {
          in_stable &= ~(1U << i);
        }
        in_cnt[i] = 0;
      }
    }
    else
    {
      in_cnt[i] = 0; // reset
    }
  }
}

uint8_t GPIO_GetInputs(void) { return in_stable & 0x3F; }
uint8_t GPIO_GetOutputs(void) { return out_state & 0x03; }

void GPIO_SetOutputs(uint8_t mask, uint8_t value)
{
  out_state = (out_state & ~mask) | (value & mask);
  write_output_hw(out_state);
}
void GPIO_SetOutputs_State(uint8_t value)
{
  out_state = value;
  write_output_hw(out_state);
}

void GPIO_GetInputsCount(int index, uint32_t *count)
{
  *count = in_count[index];
}
void GPIO_ResetInputsCount(int index)
{
  in_count[index] = 0;
}
void GPIO_ResetAllInputsCount(void)
{
  for (int i = 0; i < sizeof(in_count) / sizeof(in_count[0]); i++)
    in_count[i] = 0;
}

void convert_io_state_str(uint8_t state, uint8_t bits, char *rst, bool LSB)
{
  if (LSB)
  {
    for (int i = 0; i < bits; i++)
    {
      rst[i] = (state & (1u << i)) ? 'H' : 'L';
    }
  }
  else
  {
    for (int i = 0; i < bits; i++)
    {
      int bit = (bits - 1) - i;
      rst[i] = (state & (1u << bit)) ? 'H' : 'L';
    }
  }
  rst[bits] = '\0';
}
/* End user code. Do not edit comment generated here */

/* Start user code for adding. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
