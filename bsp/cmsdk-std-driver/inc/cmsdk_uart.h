/**
 * @file cmsdk_uart.h
 * @author bit-dots
 * @version 0.1
 * @date 2025-01-01
 * @brief This file contains the UART firmware function prototypes, macros and data types.
 */


#ifndef CMSDK_UART_H
#define CMSDK_UART_H

#include "CMSDK_CM3.h"

/* 功能状态，对应 STM32 标准库的 FunctionalState */
typedef enum
{
    UART_DISABLE = 0,
    UART_ENABLE  = 1
} UART_State;

/* 收发模式，直接复用 CTRL 寄存器的 TXEN/RXEN 位 */
#define UART_MODE_TX   CMSDK_UART_CTRL_TXEN_Msk
#define UART_MODE_RX   CMSDK_UART_CTRL_RXEN_Msk

/* 状态标志，直接复用 STATE 寄存器的位 */
#define UART_FLAG_TXBF   CMSDK_UART_STATE_TXBF_Msk
#define UART_FLAG_RXBF   CMSDK_UART_STATE_RXBF_Msk
#define UART_FLAG_TXOR   CMSDK_UART_STATE_TXOR_Msk
#define UART_FLAG_RXOR   CMSDK_UART_STATE_RXOR_Msk

/* 初始化结构体，对应 STM32 标准库的 USART_InitTypeDef。
 * CMSDK UART 没有数据位/停止位/校验位配置，只有波特率和收发模式。 */
typedef struct
{
    uint32_t uart_baud;  /*This member configures the USART communication baud rate*/
    uint32_t uart_mode;  /*Specifies wether the Receive or Transmit mode is enabled or disabled.*/
} UART_InitTypeDef;

void     uart_struct_init( UART_InitTypeDef *init );
void     uart_init( CMSDK_UART_TypeDef *UARTRX, UART_InitTypeDef *UART_InitStruct );
void     uart_cmd( CMSDK_UART_TypeDef *uart, uint32_t mode, UART_State state );
void     uart_send_data( CMSDK_UART_TypeDef *uart, uint8_t data );
uint8_t  uart_recv_data( CMSDK_UART_TypeDef *uart );
uint32_t uart_get_flag( CMSDK_UART_TypeDef *uart, uint32_t flag );
void     uart_clear_flag( CMSDK_UART_TypeDef *uart, uint32_t flag );

#endif /* CMSDK_UART_H */