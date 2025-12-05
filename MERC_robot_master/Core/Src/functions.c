#include "main.h"

void Send_Slave(uint8_t * data, uint8_t leng){
	NSS_low;
	HAL_SPI_Transmit(&hspi1,data,leng,1000);
	NSS_high;
}
void Read_sensor(void) {
		char bf[500];
    ADC_Select_Channel(ADC_CHANNEL_2);
		HAL_ADC_Start(&hadc2);
		HAL_ADC_PollForConversion(&hadc2, HAL_MAX_DELAY);
		data_adc[0]=(uint8_t)(HAL_ADC_GetValue(&hadc2)/4095.0*255);
		
		ADC_Select_Channel(ADC_CHANNEL_3);
		HAL_ADC_Start(&hadc2);
		HAL_ADC_PollForConversion(&hadc2, HAL_MAX_DELAY);
		data_adc[1]=(uint8_t)(HAL_ADC_GetValue(&hadc2)/4095.0*255);
		
		ADC_Select_Channel(ADC_CHANNEL_4);
		HAL_ADC_Start(&hadc2);
		HAL_ADC_PollForConversion(&hadc2, HAL_MAX_DELAY);
		data_adc[2]=(uint8_t)(HAL_ADC_GetValue(&hadc2)/4095.0*255);
		
		ADC_Select_Channel(ADC_CHANNEL_5);
		HAL_ADC_Start(&hadc2);
		HAL_ADC_PollForConversion(&hadc2, HAL_MAX_DELAY);
		data_adc[3]=(uint8_t)(HAL_ADC_GetValue(&hadc2)/4095.0*255);
		
		ADC_Select_Channel(ADC_CHANNEL_8);
		HAL_ADC_Start(&hadc2);
		HAL_ADC_PollForConversion(&hadc2, HAL_MAX_DELAY);
		data_adc[4]=(uint8_t)(HAL_ADC_GetValue(&hadc2)/4095.0*255);
		
}
void hanlde_TRCT(){
	uint8_t Y[5];
	Read_sensor();
	Y[0] = (data_adc[0]-14)*225/(231-14);
	Y[1] = (data_adc[1]-14)*225/(228-14);
	Y[2] = (data_adc[2]-13)*225/(222-13);
	Y[3] = (data_adc[3]-15)*225/(224-15);
	Y[4] = (data_adc[4]-12)*225/(227-12);
	
	double d_err = 16.0*(2.0*(Y[4]-Y[0])+(Y[3]-Y[1]))/(Y[0]+Y[1]+Y[2]+Y[3]+Y[4]);
	d_err = (d_err/32)*10; // ra duoc do lech % PWM
	left_motor_speed = 90 - d_err;
	right_motor_speed = 90 + d_err;
}
void Follow_Line(void) {
    int weight[5] = {-2, -1, 0, 1, 2};  // Tr?ng s? theo v? tr? c?m bi?n
    int sum = 0;
    int total = 0;
    float error = 0;

    // T?nh trung b?nh tr?ng s?
    for (int i = 0; i < 5; i++) {
        sum += data_adc[i] * weight[i]; // T?ng c? tr?ng s?
        total += data_adc[i];           // T?ng kh?ng tr?ng s?
    }

    if (total != 0) {
        error = (float)sum / total;     // Sai s? l?ch line
    } else {
        // Kh?ng ph?t hi?n line - c? th? x? l? ngo?i l? (d?ng ho?c quay d?u)
        error = 0;
    }

    // ?i?u ch?nh t?c d? d?ng co d?a tr?n sai s?
    int base_speed = 75;          // T?c d? co b?n
    float Kp = 10.0;              // H? s? t? l? di?u ch?nh
    int correction = (int)(Kp * error);

    left_motor_speed = base_speed + correction;
    right_motor_speed = base_speed - correction;

    // Gi?i h?n t? 75 d?n 100
        if (left_motor_speed > 100) left_motor_speed = 100;
        if (left_motor_speed < 80) left_motor_speed = 75;
		
        if (right_motor_speed > 100) right_motor_speed = 100;
        if (right_motor_speed < 80) right_motor_speed = 75;

}

void handle_data_in( uint8_t *data_nrf, uint8_t *data_slave){
	
	if(data_nrf[0] == '1'){  
		data_slave[0] =	0x01;	// mode dk bang tay
		if(data_nrf[1] == 's') data_slave[1] = 0x00; // stop Step motor
		else{
			data_slave[1] = 0x01; // on Step motor
			if(data_nrf[1] == 'u') data_slave[2] = 0x00; // dir for step
			else if(data_nrf[1] == 'd') data_slave[2] = 0x01;
		}
		data_slave[3] = data_nrf[2]; // %PWM 4 banh xe
		data_slave[4] = data_nrf[2];
	}
	else if(data_nrf[0] == '2'){  
		data_slave[0] =	0x02;	// mode dk tu dong
		data_slave[1] = 0x00; // not enable Step motor
		data_slave[3] = left_motor_speed;
		data_slave[4] = right_motor_speed;
		Read_sensor();
		Follow_Line();
		if (left_motor_speed !=0){
			data_slave[5] = 's';
		} else data_slave[5] = 'x';
		if (right_motor_speed !=0){
			data_slave[6] = 's';
		} else data_slave[6] = 'x';
	}
}	

