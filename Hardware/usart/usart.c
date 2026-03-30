
#include "sys.h"
#include "usart.h"

// USART0初始化，使用PA9(TX),PA10(RX)脚，115200波特率，无校验，8位数据，1位停止
// 参考例程：15.USART串口通讯实验(中断)
void Debug_USART_Init(uint32_t baud){
    /* enable GPIO clock */
    rcu_periph_clock_enable(RCU_GPIOA);  // 使能GPIOA时钟

    /* enable USART clock */
    rcu_periph_clock_enable(RCU_USART0); // 使能USART0时钟
    
    /* connect port to USARTx_Tx */
    gpio_af_set(GPIOA, GPIO_AF_7, GPIO_PIN_9);  // 复用功能7
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_9);   // PA9配置成串口输出，无上拉
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);
    
    /* connect port to USARTx_Rx */
    gpio_af_set(GPIOA, GPIO_AF_7, GPIO_PIN_10); // 复用功能7
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_10); // PA10配置成串口输入，上拉
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_10);

    /* USART configure */
    usart_deinit(USART0);
    usart_baudrate_set(USART0, baud);
    usart_word_length_set(USART0, USART_WL_8BIT);           // 8位数据
    usart_stop_bit_set(USART0, USART_STB_1BIT);             // 1位停止
    usart_parity_config(USART0, USART_PM_NONE);             // 无校验
    usart_hardware_flow_rts_config(USART0, USART_RTS_DISABLE); // 无硬件流控RTS
    usart_hardware_flow_cts_config(USART0, USART_CTS_DISABLE); // 无硬件流控CTS
    usart_transmit_config(USART0, USART_TRANSMIT_ENABLE);   // 使能发送
    usart_receive_config(USART0, USART_RECEIVE_ENABLE);     // 使能接收
    usart_enable(USART0);                                   // 使能USART0
}

/**
 * @brief  UART interrupt func.
 * @param  null
 * @retval null
 */
void DEBUG_USART_TX_IRQHandler(void)
{
    /* not used for now */
}

/**
 * @brief  UART RX interrupt func.
 * @param  null
 * @retval null
 */
void DEBUG_USART_RX_IRQHandler(void)
{
    uint8_t ucData;
    
    if((RESET != usart_interrupt_flag_get(DEBUG_USARTx, USART_INT_RBNEIE)) && 
         (RESET != usart_flag_get(DEBUG_USARTx, USART_FLAG_RBNE))){
            /* Read one byte from the receive data register */
            ucData = (uint8_t)usart_data_receive(DEBUG_USARTx);

            /* echo char back to terminal */
            usart_data_transmit(DEBUG_USARTx, ucData);        
    }
}


//////////////////////////////////////////////////////////////////
// 加入以下代码,支持printf函数,不需要选择use MicroLIB
#if 1
#pragma import(__use_no_semihosting)             
// 标准库需要的支持函数
struct __FILE 
{ 
    int handle; 

}; 

FILE __stdout;
// 定义_sys_exit()以避免使用半主机模式
void _sys_exit(int x) 
{ 
    x = x; 
} 

void _ttywrch(int ch)
{
    ch = ch;
} 

// 重定义fputc函数
/* retarget the C library printf function to the USART */
int fputc(int ch, FILE *f)
{
    usart_data_transmit(DEBUG_USARTx, (uint8_t)ch);
    while(RESET == usart_flag_get(DEBUG_USARTx, USART_FLAG_TBE));
    return ch;
}

int fgetc(FILE *f)
{
    /* get a char */
        while(usart_flag_get(DEBUG_USARTx, USART_FLAG_RBNE) == RESET);
        /* Read one byte from the receive data register */
        return (int)usart_data_receive(DEBUG_USARTx);   
}

#endif 
