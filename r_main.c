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
 * File Name    : r_main.c
 * Version      : CodeGenerator for RL78/G12 V2.04.07.02 [17 Nov 2023]
 * Device(s)    : R5F1026A
 * Tool-Chain   : CCRL
 * Description  : This file implements main function.
 * Creation Date: 2025/10/28
 ***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "r_cg_macrodriver.h"
#include "r_cg_cgc.h"
#include "r_cg_port.h"
#include "r_cg_serial.h"
#include "r_cg_timer.h"
#include "r_cg_wdt.h"
#include "r_cg_it.h"
/* Start user code for include. Do not edit comment generated here */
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
struct IO_STRUCT
{
    uint8_t in_state;
    uint8_t out_state;
};

struct GLOBAL_DATA_STRUCT
{
    struct IO_STRUCT io;
    uint8_t debounce_ms;
};

struct GLOBAL_DATA_STRUCT global_data;
enum log_level_types system_log_level = LOG_LEVEL_DEBUG;
extern bool timer_constperiod_event;

at_config_t global_cfg = {
    .rpt_ms = DEFAULT_RPT_MS,
    .urc_en = DEFAULT_URC_EN,
    .debounce_ms = DEBOUNCE_MS,
    .out_state = 0B00000000,
};

uint8_t receive_buffer[128];
void global_data_init(void);
void AT_Init(void);
/* End user code. Do not edit comment generated here */
void R_MAIN_UserInit(void);

/***********************************************************************************************************************
 * Function Name: main
 * Description  : This function implements main function.
 * Arguments    : None
 * Return Value : None
 ***********************************************************************************************************************/
void main(void)
{
    R_MAIN_UserInit();
    /* Start user code. Do not edit comment generated here */
    AT_Init();
    AT_SetVersion("SQIO6I2O", "1.0.0");
    R_UART0_Receive(receive_buffer, 128);
    while (1U)
    {
        if (uart0_receive_end)
        {
            uart0_receive_end = false;
            at_parse_line((char *)receive_buffer);
            memset(receive_buffer + 0, 0, 128);
            R_UART0_Receive(receive_buffer, 128);
        }
        if (timer_constperiod_event) // 1 sec
        {
            timer_constperiod_event = false;
            // log_message(LOG_LEVEL_DEBUG, "hello lora");
            R_WDT_Restart();
        }
        if (timer_ms_event) // 1 ms
        {
            timer_ms_event = false;
            GPIO_Task_1ms();
            if (global_cfg.rpt_ms > 0)
            {
                static uint16_t rpt_cnt = 0;
                rpt_cnt++;
                if (rpt_cnt >= global_cfg.rpt_ms)
                {
                    rpt_cnt = 0;
                    uart_sent_input_state(MESSAGE_PERIODIC_MESSAGE, GPIO_GetInputs());
                }
            }
            static int counter = 0;
            if (counter >= 50)
            {
                counter = 0;
                uart0_tx_check_and_start();
            }
            counter++;
        }
    }
    /* End user code. Do not edit comment generated here */
}

/***********************************************************************************************************************
 * Function Name: R_MAIN_UserInit
 * Description  : This function adds user code before implementing main function.
 * Arguments    : None
 * Return Value : None
 ***********************************************************************************************************************/
void R_MAIN_UserInit(void)
{
    /* Start user code. Do not edit comment generated here */
    EI();
    R_TAU0_Channel0_Start(); // main loop
    GPIO_Init();
    global_data_init();
    R_UART0_Start();
    uart_tx_init();
    /* End user code. Do not edit comment generated here */
}

/* Start user code for adding. Do not edit comment generated here */
void global_data_init(void)
{
    global_data.io.in_state = GPIO_GetInputs();
    global_data.io.out_state = GPIO_GetOutputs();
    global_data.debounce_ms = DEBOUNCE_MS;
}

void delay_ms(uint16_t ms)
{
    uint32_t start = millis();
    while ((millis() - start) < ms)
        ;
}
/* End user code. Do not edit comment generated here */
