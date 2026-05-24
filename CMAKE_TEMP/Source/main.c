/************************************************************************************************/
/**
* @file               main.c
* @author             MCU Ecosystem Development Team
* @brief              该示例展示SPI主模式下，使用GPIO作为NSS片选信号，进行全双工数据收发的功能。
*                     SPI采用查询方式进行通信，通信速率为PCLK的32分频，即1.5MHz。
*
*
**************************************************************************************************
* @attention
* Copyright (c) CEC Huada Electronic Design Co.,Ltd. All rights reserved.
*
**************************************************************************************************
*/

/*------------------------------------------includes--------------------------------------------*/
#include "main.h"

/*--------------------------------------------variables-----------------------------------------*/
uint8_t g_send_buffer[8] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
uint8_t g_recv_buffer[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

#define WS2812_LED_NUM  1       // 灯带LED数量
#define SPI_BUF_LEN     WS2812_LED_NUM * 24  // 每个LED24位颜色数据
// SPI发送缓冲区（存储编码后的WS2812数据）
uint8_t spi_tx_buf[SPI_BUF_LEN] = {0};
/**
 * @brief  SPI字节发送函数
 * @param  data：要发送的字节
 */
void SPI1_Send_Byte(uint8_t data)
{
    // // 等待发送缓冲区空
    // while(!(SPI1->SR & SPI_SR_TXE));
    // SPI1->DR = data;
    // // 等待发送完成
    // while(SPI1->SR & SPI_SR_BSY);

        /* 等待发送数据寄存器为空 */
    while(std_spi_get_flag(SPI_FLAG_TXFE) != SPI_FLAG_TXFE);
    /* 发送数据 */ 
    SPI1->DR = data;
}

/**
 * @brief  WS2812单比特编码（将0/1转为SPI发送的字节）
 * @param  bit：0或1
 * @retval 编码后的SPI字节
 */
uint8_t WS2812_Encode_Bit(uint8_t bit)
{
    // 48MHz主频下，24MHz SPI时钟：
    // 1码：0xF0（高电平833ns，低电平417ns），匹配WS2812的1码时序
    // 0码：0xC0（高电平417ns，低电平833ns），匹配WS2812的0码时序
    return bit ? 0xF0 : 0xC0;
}

/**
 * @brief  封装单个LED的RGB颜色数据到SPI缓冲区
 * @param  index：LED序号（从0开始）
 * @param  r：红亮度(0-255)
 * @param  g：绿亮度(0-255)
 * @param  b：蓝亮度(0-255)
 * @note   WS2812数据顺序：G(7-0) → R(7-0) → B(7-0)
 */
void WS2812_Set_Color(uint16_t index, uint8_t r, uint8_t g, uint8_t b)
{
    uint16_t buf_pos = index * 24;
    uint8_t i;
    
    // 封装绿色通道（8位）
    for(i = 0; i < 8; i++)
    {
        spi_tx_buf[buf_pos + i] = WS2812_Encode_Bit((g >> (7 - i)) & 0x01);
    }
    // 封装红色通道（8位）
    for(i = 0; i < 8; i++)
    {
        spi_tx_buf[buf_pos + 8 + i] = WS2812_Encode_Bit((r >> (7 - i)) & 0x01);
    }
    // 封装蓝色通道（8位）
    for(i = 0; i < 8; i++)
    {
        spi_tx_buf[buf_pos + 16 + i] = WS2812_Encode_Bit((b >> (7 - i)) & 0x01);
    }
}

/**
 * @brief  发送缓冲区数据到WS2812灯带
 * @note   发送完成后添加复位信号（低电平≥50μs）
 */
void WS2812_Send_Data(void)
{
    uint16_t i;
    // 发送所有编码后的数据
    for(i = 0; i < SPI_BUF_LEN; i++)
    {
        SPI1_Send_Byte(spi_tx_buf[i]);
    }
//    // 复位信号：低电平≥50μs（这里延时60μs，48MHz下约2880个指令周期）
//    for(i = 0; i < 3000; i++);
    SPI1_Send_Byte(0XFF);
    SPI1_Send_Byte(0XFF);
    SPI1_Send_Byte(0X00);
}

/**
 * @brief  延时函数（粗略延时，48MHz主频）
 * @param  ms：延时毫秒数
 */
void Delay_ms(uint16_t ms)
{
    uint32_t i, j;
    for(i = 0; i < ms; i++)
    {
        for(j = 0; j < 48000; j++);
    }
}

/*-------------------------------------------functions------------------------------------------*/
int main(void)
{
    uint32_t index = 0;
    
    /* 配置系统时钟 */
    system_clock_config();
    
    /* GPIO初始化 */
    gpio_init();

    /* SPI初始化 */
    spi1_init();
    std_gpio_reset_pin(NSS_PORT, NSS_PIN);
    std_spi_set_nss_output(SPI_NSS_OUTPUT_LOW);
    std_delay_init();
    //SPI1_Send_Byte(0xc0);
    // /* SPI主机模式,拉低片选信号 */
    // std_gpio_reset_pin(NSS_PORT, NSS_PIN);
    // std_spi_set_nss_output(SPI_NSS_OUTPUT_LOW);

    // /* SPI数据传输 */
    // for(index=0; index<8; index++)
    // {
    //     /* 等待发送数据寄存器为空 */
    //     while(std_spi_get_flag(SPI_FLAG_TXFE) != SPI_FLAG_TXFE);
    //     /* 发送数据 */ 
    //     std_spi_write_data(g_send_buffer[index]);
        
    //     /* 等待接收数据寄存器非空 */
    //     while(std_spi_get_flag(SPI_FLAG_RXFNE) != SPI_FLAG_RXFNE);
    //     /* 接收数据 */ 
    //     g_recv_buffer[index] = std_spi_read_data();
    // }

    // /* SPI主机拉高片选信号，结束通信 */
    // while(!std_spi_get_flag(SPI_FLAG_TXFE));
    // while(std_spi_get_flag(SPI_FLAG_BUSY));
    // std_spi_set_nss_output(SPI_NSS_OUTPUT_HIGH);
    // std_gpio_set_pin(NSS_PORT, NSS_PIN);
    
         WS2812_Set_Color(0, 0, 0, 0);
         WS2812_Send_Data();
         std_delayms(1000);
//         WS2812_Set_Color(0, 0, 0, 0);
//         WS2812_Send_Data();
    while(1)
    {
        // WS2812_Set_Color(0, 255, 0, 0);
        //  WS2812_Set_Color(0, 0, 0, 255/20);
        //  WS2812_Send_Data();
        // std_delayms(1000);
         WS2812_Set_Color(0, 0, 255/20,0);
         WS2812_Send_Data();
        std_delayms(1000);
         WS2812_Set_Color(0, 255/20, 0,0);
         WS2812_Send_Data();
        std_delayms(1000);
//        WS2812_Send_Data();
    }
}












