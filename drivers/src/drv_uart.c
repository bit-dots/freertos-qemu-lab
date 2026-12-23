/**
 * @file drv_uart.c
 * @author bit-dots
 * @version 0.1
 * @date 2025-01-01
 * @brief UART 驱动实现
 */


#include <stddef.h>

#include "cmsdk_uart.h"
#include "drv_uart.h"


 /********************************** private macro define start ***************************************/
 #define DRV_CONSOLE_UART CMSDK_UART0  // UART0 is used for console output
/********************************** private macro define end ******************************************/


/**
 * @brief 初始化 UART
 * @param None
 * @return None
 */
void drv_uart_init(void)
{
    UART_InitTypeDef uart_init_struct;
    uart_struct_init(&uart_init_struct);
    uart_init_struct.uart_baud = 115200;
    uart_init_struct.uart_mode = UART_MODE_TX | UART_MODE_RX;
    uart_init(DRV_CONSOLE_UART, &uart_init_struct);
}

/**
 * @brief 通过控制台 UART 发送一帧数据
 * @param data: 待发送数据的缓冲区指针
 * @param len: 待发送的字节数
 * @return None
 */
void drv_uart_send(uint8_t *data, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++)
    {
        uart_send_data(DRV_CONSOLE_UART, data[i]);
    }
}

/**
 * @brief newlib printf 重定向：把标准输出写到控制台 UART
 * @param fd: 文件描述符（未使用）
 * @param buf: 待输出数据的缓冲区
 * @param len: 待输出的字节数
 * @return 实际写入的字节数
 */
int _write(int fd, const void *buf, size_t len)
{
    (void)fd;
    drv_uart_send((uint8_t *)buf, (uint32_t)len);
    return (int)len;
}