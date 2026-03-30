#ifndef __USART_H
#define __USART_H
#include "stdio.h"	
#include "sys.h"
#include "gd32f407v_start.h"


// USART0 - PA9(TX), PA10(RX)
#define  DEBUG_USARTx                   USART0
#define  DEBUG_USART_CLK                RCU_USART0
#define  DEBUG_USART_BAUDRATE           115200U

// USART0 GPIO
#define  DEBUG_USART_GPIO_CLK           RCU_GPIOA

#define  DEBUG_USART_TX_GPIO_PORT       GPIOA
#define  DEBUG_USART_TX_GPIO_PIN        GPIO_PIN_9
#define  DEBUG_USART_RX_GPIO_PORT       GPIOA
#define  DEBUG_USART_RX_GPIO_PIN        GPIO_PIN_10

#define  DEBUG_USART_IRQ                USART0_IRQn
#define  DEBUG_USART_IRQHandler         USART0_IRQHandler

#define  DEBUG_USART_AF                 GPIO_AF_7



void DEBUG_USART_TX_IRQHandler(void);
void DEBUG_USART_RX_IRQHandler(void);
void Debug_USART_Init(uint32_t baud);


#endif


