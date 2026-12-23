/**
 * @file cmsdk_uart.c
 * @author bit-dots
 * @version 0.1
 * @date 2025-01-01
 * @brief This provide all the UART firmware functions.
 */


#include "cmsdk_uart.h"

/**************************uart private macros define start************************/

#define CMSDK_UART_PCLK_HZ (25000000UL)  // MPS2 AN385 的 CMSDK 外设时钟与 CPU 同频：25 MHz

/**************************uart private macros define end************************/

/**
 * @brief Inintialize the UART peripheral according to the
 *        parameters in the UART_InitTypeDef.
 * @param UARTRX: select the UART peripheral.
 *        this parameter can be one of the following values:
 *        CMSDK_UART0, CMSDK_UART1, CMSDK_UART2, CMSDK_UART3, CMSDK_UART4.
 * @param UART_InitStruct: pointer to a UART_InitTypeDef structure
 *        that contains the configuration parameters for the UART peripheral.
 * @return None
 */
void uart_init( CMSDK_UART_TypeDef *UARTRX, UART_InitTypeDef *UART_InitStruct )
{
    UARTRX->BAUDDIV = CMSDK_UART_PCLK_HZ / UART_InitStruct->uart_baud;
    UARTRX->CTRL    = UART_InitStruct->uart_mode;
}


/**
 * @brief Fill each UART_InitTypeDef member with its default value.
 * @param UART_InitStruct: pointer to a UART_InitTypeDef structure
 *        which will be initialized.
 * @return None
 */
void uart_struct_init( UART_InitTypeDef *UART_InitStruct )
{
    UART_InitStruct->uart_baud = 9600;
    UART_InitStruct->uart_mode = UART_MODE_TX | UART_MODE_RX;
}

/**
 * @brief Enables or disables the specified UART transmit or receive mode.
 * @param uart: select the UART peripheral.
 *        this parameter can be one of the following values:
 *        CMSDK_UART0, CMSDK_UART1, CMSDK_UART2, CMSDK_UART3, CMSDK_UART4.
 * @param mode: specifies the mode to be enabled or disabled.
 *        this parameter can be one or a combination of the following values:
 *        UART_MODE_TX, UART_MODE_RX.
 * @param state: new state of the specified mode.
 *        this parameter can be: UART_ENABLE or UART_DISABLE.
 * @return None
 */
void uart_cmd( CMSDK_UART_TypeDef *uart, uint32_t mode, UART_State state )
{
    if( state == UART_ENABLE )
    {
        uart->CTRL |= mode;
    }
    else
    {
        uart->CTRL &= ~mode;
    }
}

/**
 * @brief Transmits a single byte through the UART peripheral.
 * @param uart: select the UART peripheral.
 *        this parameter can be one of the following values:
 *        CMSDK_UART0, CMSDK_UART1, CMSDK_UART2, CMSDK_UART3, CMSDK_UART4.
 * @param data: the byte to be transmitted.
 * @return None
 */
void uart_send_data( CMSDK_UART_TypeDef *uart, uint8_t data )
{
    /* TXBF=1 表示发送缓冲仍满（忙），等它变 0 才能写下一字节 */
    while( uart->STATE & CMSDK_UART_STATE_TXBF_Msk )
    {
    }
    uart->DATA = data;
}

/**
 * @brief Receives a single byte from the UART peripheral.
 * @param uart: select the UART peripheral.
 *        this parameter can be one of the following values:
 *        CMSDK_UART0, CMSDK_UART1, CMSDK_UART2, CMSDK_UART3, CMSDK_UART4.
 * @return The received byte.
 */
uint8_t uart_recv_data( CMSDK_UART_TypeDef *uart )
{
    /* RXBF=1 表示接收缓冲有数据可读 */
    while( !( uart->STATE & CMSDK_UART_STATE_RXBF_Msk ) )
    {
    }
    return ( uint8_t )( uart->DATA & 0xFFUL );
}

/**
 * @brief Checks whether the specified UART flag is set or not.
 * @param uart: select the UART peripheral.
 *        this parameter can be one of the following values:
 *        CMSDK_UART0, CMSDK_UART1, CMSDK_UART2, CMSDK_UART3, CMSDK_UART4.
 * @param flag: specifies the flag to check.
 *        this parameter can be one of the following values:
 *        UART_FLAG_TXBF, UART_FLAG_RXBF, UART_FLAG_TXOR, UART_FLAG_RXOR.
 * @return The state of the specified flag (non-zero if set, 0 otherwise).
 */
uint32_t uart_get_flag( CMSDK_UART_TypeDef *uart, uint32_t flag )
{
    return ( uart->STATE & flag );
}

/**
 * @brief Clears the specified UART overrun flag.
 * @param uart: select the UART peripheral.
 *        this parameter can be one of the following values:
 *        CMSDK_UART0, CMSDK_UART1, CMSDK_UART2, CMSDK_UART3, CMSDK_UART4.
 * @param flag: specifies the flag to clear.
 *        this parameter can be one of the following values:
 *        UART_FLAG_TXOR, UART_FLAG_RXOR.
 * @return None
 */
void uart_clear_flag( CMSDK_UART_TypeDef *uart, uint32_t flag )
{
    /* 溢出标志（TXOR/RXOR）与其中断共享位号，写 INTCLEAR 对应位即可清除 */
    uart->INTCLEAR = flag;
}