#ifndef NRF24_H
#define NRF24_H

#include <stdint.h>
#include "main.h"
//-------REGISTER NRF24-------------------
#define READ_REG_NRF        0x00  // L?nh ð?c thanh ghi
#define WRITE_REG_NRF       0x20  // L?nh ghi vào thanh ghi
#define R_RX_PAYLOAD    0x61  // L?nh ð?c d? li?u t? RX FIFO
#define W_TX_PAYLOAD    0xA0  // L?nh ghi d? li?u vào TX FIFO
#define FLUSH_TX        0xE1
#define FLUSH_RX        0xE2

// Các thanh ghi dia chi
#define CONFIG          0x00  
#define EN_AA           0x01 
#define EN_RXADDR       0x02  
#define SETUP_AW        0x03  
#define SETUP_RETR      0x04  
#define RF_CH           0x05  
#define RF_SETUP        0x06  
#define STATUS          0x07 
#define OBSERVE_TX      0x08  
#define CD              0x09  

// Ðia chi thanh ghi cho tung pipe nhan (RX)
#define RX_ADDR_P0      0x0A  // Ð?a ch? nh?n cho pipe 0
#define RX_ADDR_P1      0x0B  // Ð?a ch? nh?n cho pipe 1
#define RX_ADDR_P2      0x0C  // Ð?a ch? nh?n cho pipe 2
#define RX_ADDR_P3      0x0D  // Ð?a ch? nh?n cho pipe 3
#define RX_ADDR_P4      0x0E  // Ð?a ch? nh?n cho pipe 4
#define RX_ADDR_P5      0x0F  // Ð?a ch? nh?n cho pipe 5

// Ðia chi thanh ghi cho TX
#define TX_ADDR         0x10  // Ð?a ch? g?i

// Ðo rong gói tin cho tung pipe
#define RX_PW_P0        0x11  // Ð? r?ng gói tin cho pipe 0
#define RX_PW_P1        0x12  // Ð? r?ng gói tin cho pipe 1
#define RX_PW_P2        0x13  // Ð? r?ng gói tin cho pipe 2
#define RX_PW_P3        0x14  // Ð? r?ng gói tin cho pipe 3
#define RX_PW_P4        0x15  // Ð? r?ng gói tin cho pipe 4
#define RX_PW_P5        0x16  // Ð? r?ng gói tin cho pipe 5

// Quan ly FIFO
#define FIFO_STATUS     0x17  // Tr?ng thái FIFO
//------
#define CNS_low  HAL_GPIO_WritePin(CNS_GPIO_Port, CNS_Pin, 0)
#define CNS_high HAL_GPIO_WritePin(CNS_GPIO_Port, CNS_Pin, 1)
#define CE_low   HAL_GPIO_WritePin(CE_GPIO_Port,CE_Pin,0)
#define CE_high  HAL_GPIO_WritePin(CE_GPIO_Port,CE_Pin,1)

#define length_data 6
extern uint8_t address[5];
extern uint8_t data_out[length_data];
extern uint8_t data_int[length_data];

extern uint8_t data_slave[7];

//----------------------------
#define SPI_port hspi2  // chon giao tiep SPI

void main_function(void);
void DWT_Delay_Init(void);
void delay_us(uint32_t us);

void Clear_Data(uint8_t *data);
void nrf24_write_cmd(uint8_t reg);
void nrf24_write_reg(uint8_t reg, uint8_t data);
uint8_t nrf24_read_reg(uint8_t reg);
void nrf24_transmit(uint8_t reg, uint8_t *data, uint8_t leng_data);
void nrf24_receive(uint8_t reg, uint8_t *data, uint8_t leng_data);

void nrf24_tx(void);
uint8_t nrf24_rx(void);

uint8_t init_tx(uint8_t channel, uint8_t payload_width);
uint8_t init_rx(uint8_t channel, uint8_t payload_width);
#endif