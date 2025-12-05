#include "NRF24.h"
#include <stdio.h>
//Global Variables---------------------------- 
uint8_t address[]={0x05,0x12,0x20,0x03,0xBB};
uint8_t data_out[length_data];
uint8_t data_in[length_data];
//uint8_t data_slave[7]={2,0,1,80,80,'w','w'};
uint8_t data_slave[7];
//---------FUNCTIONS-----------------------
void DWT_Delay_Init(void){
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;  // Cho phep truy cap DWT
	DWT->CYCCNT = 0;  // Reset bo dem
	DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;  // Bat bo dem
}
void delay_us(uint32_t us){
	uint32_t start = DWT->CYCCNT;  // L?y giá tr? hi?n t?i c?a b? d?m
	uint32_t ticks = (HAL_RCC_GetHCLKFreq() / 1000000) * us;  // S? chu k? c?n d?m
	while ((DWT->CYCCNT - start) < ticks);  // Ð?i cho d?n khi d?t s? chu k? mong mu?n
}
void Clear_Data(uint8_t *data){
	for(uint8_t i=0;i<length_data;i++) data[i] = ' ';
}
void nrf24_write_cmd(uint8_t reg){
	CNS_low;
	delay_us(10);
	HAL_SPI_Transmit(&SPI_port,&reg,1,1000);
	delay_us(10);
	CNS_high;
	delay_us(20);
}

void nrf24_write_reg(uint8_t reg, uint8_t data){
	uint8_t reg_out = WRITE_REG_NRF | reg;
	CNS_low;
	delay_us(10);
	HAL_SPI_Transmit(&SPI_port,&reg_out,1,1000);
	delay_us(10);
	HAL_SPI_Transmit(&SPI_port,&data,1,1000);
	delay_us(10);
	CNS_high;
	delay_us(20);
}

uint8_t nrf24_read_reg(uint8_t reg){
	uint8_t data;
	uint8_t reg_out = READ_REG_NRF | reg;
	CNS_low;
	delay_us(10);
	HAL_SPI_Transmit(&SPI_port,&reg_out,1,1000);
	delay_us(10);
	HAL_SPI_Receive(&SPI_port,&data,1,1000);
	delay_us(10);
	CNS_high;
	delay_us(20);
	return data;
}
void nrf24_transmit(uint8_t reg, uint8_t *data, uint8_t leng_data){
	CNS_low;
	delay_us(10);
	HAL_SPI_Transmit(&SPI_port,&reg,1,1000);
	delay_us(10);
	HAL_SPI_Transmit(&SPI_port,data,leng_data,1000);
	delay_us(10);
	CNS_high;
}
void nrf24_receive(uint8_t reg, uint8_t *data, uint8_t leng_data){
	CNS_low;
	delay_us(10);
	HAL_SPI_Transmit(&SPI_port,&reg,1,1000);
	delay_us(10);
	HAL_SPI_Receive(&SPI_port,data,leng_data,1000);
	delay_us(10);
	CNS_high;
}
//------------TRANSMIT/RECEIVE FUNCTIONS---------------
void nrf24_tx(void){
	uint8_t j=0;
	do{
		//-------------------- sending data
		CE_low;
      
		nrf24_write_reg(STATUS, 0x70); //reset status
		nrf24_write_cmd(FLUSH_TX); // xoa data dem truoc dod
		//----------- transmit
		nrf24_transmit(W_TX_PAYLOAD,data_out,length_data);
		//--------delay to transmit data---------
		CE_high;
    HAL_Delay(10);
    CE_low;
   //------------------------ end sending
      j = nrf24_read_reg(STATUS) & 0x20;
	}
	while(j==0);
}

uint8_t nrf24_rx(void){
uint8_t stt1;
Clear_Data(data_in);
//nrf24_write_cmd(FLUSH_RX);
	do{
	stt1=nrf24_read_reg(FIFO_STATUS);
	//stt2=nrf24_read_reg(STATUS)&0x40;
	}
	while((stt1 & 0x02)==0);
  nrf24_receive(R_RX_PAYLOAD,data_in,length_data);
	
//delay_us(20);
nrf24_write_reg(STATUS, 0x40);
CE_high;
return stt1;
}
//--------INIT FUNCTIONS---------------
uint8_t init_tx(uint8_t channel, uint8_t payload_width){
	uint8_t Wr_AD;
	
	CE_low;
	
	nrf24_write_reg(CONFIG, 0x0E); // PWR_UP, PRIM_RX = 0, CRC 2byte, EN_CRC
	HAL_Delay(2);
	nrf24_write_reg(EN_AA, 0x01);  // bat ack p0
	nrf24_write_reg(EN_RXADDR,0x01);
	//---------add dia chi TX_ADDR-------------
	Wr_AD = WRITE_REG_NRF | TX_ADDR;
	nrf24_transmit(Wr_AD,address,5);
	delay_us(20);
	//--------add dia chi RX_ADDR_P0------------
	Wr_AD = WRITE_REG_NRF | RX_ADDR_P0;
	nrf24_transmit(Wr_AD,address,5);
	delay_us(20);
	
	nrf24_write_reg(SETUP_AW, 0x03); //2 3 4 5 byte can trunng khop voi thiet bi RX
	nrf24_write_reg(SETUP_RETR, 0xAF); // tu dong truyen lai neu loi
	nrf24_write_reg(RF_CH, channel);  // 0-127 channel can trunng khop voi thiet bi RX
	nrf24_write_reg(RF_SETUP, 0x07);  // 1Mbps, công suat -0dBm, co LNA
	nrf24_write_reg(RX_PW_P0, payload_width);
	uint8_t i = nrf24_read_reg(STATUS);
	CE_low;
	return i;
}

uint8_t init_rx(uint8_t channel, uint8_t payload_width) {
    uint8_t  Wr_AD;
	
    CE_low;
	
    nrf24_write_reg(CONFIG, 0x0F); // PWR_UP, PRIM_RX = 1, CRC 2byte
    HAL_Delay(2);
    nrf24_write_reg(EN_AA, 0x01);  // bat p0 ack
    nrf24_write_reg(EN_RXADDR, 0x01); //  bat  pipe 0 
    nrf24_write_reg(SETUP_AW, 0x03); // 2 3 4 5 byte can trunng khop voi thiet bi TX
    nrf24_write_reg(SETUP_RETR,0xAF);
    nrf24_write_reg(RF_CH, channel);  // 0-127 channel can trunng khop voi thiet bi TX
    nrf24_write_reg(RF_SETUP, 0x07);  // 1Mbps, công suat -0dBm, LNA
    
    nrf24_write_reg(STATUS, 0x70);
    
    //address cho RX_ADDR_P0
		Wr_AD = WRITE_REG_NRF | RX_ADDR_P0;
		nrf24_transmit(Wr_AD,address,5);
    delay_us(20);
    // address cho TX_ADDR
		Wr_AD = WRITE_REG_NRF | TX_ADDR;
		nrf24_transmit(Wr_AD,address,5);
    delay_us(20);
		
    nrf24_write_reg(RX_PW_P0, payload_width);
		nrf24_write_reg(STATUS, 0x40);		
    CE_high; 
		
    uint8_t i=nrf24_read_reg(CONFIG);
    return i;
}

//--------MAIN FUNCTION--------------------
void main_function(void){
	DWT_Delay_Init();
	uint8_t i = init_rx(110,length_data);
	HAL_TIM_PWM_Start(&htim4,TIM_CHANNEL_1); // PCL = 479, Per = 999
	//__HAL_TIM_SET_COMPARE(&htim4,TIM_CHANNEL_1,40); //40 130 
	uint8_t pwm_servo = 130 ;
	/*
	uint8_t in_print[8] = "START: ";
	//uint8_t i = init_rx(110,length_data);
	uint8_t endl[6] = " end\n";
	char bf[10];
	sprintf(bf,"%d",i);
	HAL_UART_Transmit(&huart1,in_print,8,10);
	HAL_UART_Transmit(&huart1,(uint8_t*)bf,3,10);
	HAL_UART_Transmit(&huart1,endl,6,10);
	*/

	while(1){
		//nrf24_rx();  // cho vao ham ngat cua chan IQR
		handle_data_in(data_in,data_slave);
		Send_Slave(data_slave,7);
		
		pwm_servo = 40 + data_in[3]/2;
		__HAL_TIM_SET_COMPARE(&htim4,TIM_CHANNEL_1,pwm_servo);
		HAL_Delay(200);
			
	}
}