#include <main.h>


#INT_SSP
void ngat_SSP(){

}
void SPI_init_master(){
set_tris_c(0x10);
setup_spi(SPI_MASTER|SPI_L_TO_H|SPI_XMIT_L_TO_H|SPI_CLK_DIV_16|SPI_SAMPLE_AT_MIDDLE);
enable_interrupts(INT_SSP);
output_high(NRF_CNS);
}
//--------interface NRF24-----------------
void nrf24_write_cmd(unsigned int8 reg){
output_low(NRF_CNS);
delay_us(10);
spi_write(reg);
delay_us(10);
output_high(NRF_CNS);
delay_us(20);
}

void nrf24_write_reg(unsigned int8 reg, unsigned int8 data){
output_low(NRF_CNS);
delay_us(10);
spi_write(WRITE_REG | reg);
delay_us(10);
spi_write(data);
delay_us(10);
output_high(NRF_CNS);
delay_us(20);
}

unsigned int8 nrf24_read_reg(unsigned int8 reg){
unsigned int8 data;
output_low(NRF_CNS);
delay_us(10);
spi_write(READ_REG | reg);
delay_us(10);
data=spi_read(0xFF);
delay_us(10);
output_high(NRF_CNS);
delay_us(20);
return data;
}
//---------------------------------------
void NRF24_TX(){
unsigned int8 i,j;
   do{
   //-------------------- sending data
      output_low(NRF_CE);
      
      nrf24_write_reg(STATUS, 0x70); //reset status
      nrf24_write_cmd(FLUSH_TX); // xoa data dem truoc dod
      //----------- transmit
      output_low(NRF_CNS);
      delay_us(10);
      spi_write(W_TX_PAYLOAD);
       for(i=0;i<length_data;i++){
        delay_us(10);
        spi_write(data_out[i]);
       }
      delay_us(10);
      output_high(NRF_CNS);
      //---------------
      output_high(NRF_CE);
      delay_ms(10);
      output_low(NRF_CE);
   //------------------------ end sending
      j=nrf24_read_reg(STATUS) & 0x20;
   }
   while(j==0);
}

unsigned int8 init_TX(unsigned int8 channel,unsigned int8 payload_width) {
    unsigned int8 i;
    output_low(NRF_CE);
    nrf24_write_reg(CONFIG, 0x0E); // PWR_UP, PRIM_RX = 0, CRC 2byte, EN_CRC
    delay_ms(2);
    nrf24_write_reg(EN_AA, 0x01);  // bat ack p0
    nrf24_write_reg(EN_RXADDR,0x01);
    
    //nrf24_write_reg(STATUS, 0x70);
    //address cho TX_ADDR
    output_low(NRF_CNS);
    delay_us(10);
    spi_write(WRITE_REG | TX_ADDR);
    for(i=0;i<5;i++)
    {
    delay_us(10);
    spi_write(address[i]);
    }
    delay_us(10);
    output_high(NRF_CNS);
    delay_us(20);
    // address cho RX_ADDR_P0
    output_low(NRF_CNS);
    delay_us(10);
    spi_write(WRITE_REG | RX_ADDR_P0);
    for(i=0;i<5;i++)
    {
    delay_us(10);
    spi_write(address[i]);
    }
    delay_us(10);
    output_high(NRF_CNS);
    delay_us(20);
    
    nrf24_write_reg(SETUP_AW, 0x03); //2 3 4 5 byte can trunng khop voi thiet bi RX
    nrf24_write_reg(SETUP_RETR, 0xAF); // tu dong truyen lai neu loi
    nrf24_write_reg(RF_CH, channel);  // 0-127 channel can trunng khop voi thiet bi RX
    nrf24_write_reg(RF_SETUP, 0x07);  // 1Mbps, công suat -0dBm, co LNA
    nrf24_write_reg(RX_PW_P0,payload_width);
    i=nrf24_read_reg(STATUS);
    output_low(NRF_CE);  
    return i;
}

void handle(){
   if(input(L_tren)==0) data_out[0] = 'w';
   else if(input(L_duoi)==0) data_out[0] = 's';
   else if(input(L_trai)==0) data_out[0] = 'a';
   else if(input(L_phai)==0) data_out[0] = 'd';
   else data_out[0] = 'x';
   
   if(input(R_tren)==0) data_out[1] = 'w';
   else if(input(R_duoi)==0) data_out[1] = 's';
   else if(input(R_trai)==0) data_out[1] = 'a';
   else if(input(R_phai)==0) data_out[1] = 'd';
   else data_out[1] = 'x';
   
   NRF24_TX();
}
void main()
{
SPI_init_master();
enable_interrupts(GLOBAL);
int8 stt;
stt = init_TX(15,length_data);
   while(TRUE)
   {
   handle();
   
   delay_us(200);
   }
}
