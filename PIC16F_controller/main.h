#include <16F887.h>
#device ADC=16

#FUSES NOWDT                    //No Watch Dog Timer
#FUSES NOBROWNOUT               //No brownout reset
#FUSES NOLVP                    //No low voltage prgming, B3(PIC16) or B5(PIC18) used for I/O

#use delay(crystal=20000000)

//-------- ----------REGISTER NEF24-----------------------------------
#define READ_REG        0x00  // L?nh ð?c thanh ghi
#define WRITE_REG       0x20  // L?nh ghi vào thanh ghi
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

// Global Variables----------------------------
#define length_data  2
const int8 address[5]={0x05,0x12,0x20,0x03,0xAA};
unsigned int8 data_out[length_data];
 
#define NRF_CE   PIN_D2
#define NRF_CNS  PIN_D3

#define L_trai PIN_D4
#define L_phai PIN_D5
#define L_tren PIN_D6
#define L_duoi PIN_D7

#define R_duoi PIN_B0
#define R_tren PIN_B1
#define R_trai PIN_B2
#define R_phai PIN_B3


