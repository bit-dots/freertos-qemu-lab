/**
 * @file drv_uart.h
 * @author bit-dots
 * @version 0.1
 * @date 2025-01-01
 * @brief UART 驱动接口
 */


#ifndef DRV_UART_H
#define DRV_UART_H

#include <stdint.h>

void drv_uart_init(void);
void drv_uart_send(uint8_t *data, uint32_t len);



#endif /* DRV_UART_H */