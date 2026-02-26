#include "SPI.h"
#include "main.h"  // For CS pin definitions

uint8_t data_out_buffer[3] = {0,0,0};
uint16_t data_out = 0;
uint8_t flag_read_done = 1;

void disable_slave(){

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

void enable_slave(){

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);

}

HAL_StatusTypeDef  spi_write(uint8_t adress, uint16_t value){

	uint8_t value_msb = (value >> 8) & 0xFF;
	uint8_t value_lsb = value & 0xFF;

	uint8_t data[3] = {adress, value_msb,value_lsb};

	enable_slave();

	HAL_StatusTypeDef status = HAL_SPI_Transmit_IT(&hspi1, data, 3);

	return status;
}


HAL_StatusTypeDef spi_read(SPI_HandleTypeDef *hspi, uint8_t adress)
{


	uint8_t send_data[3] = {adress, 0,0};

    // Pull CS low
	enable_slave();

	HAL_StatusTypeDef status = HAL_SPI_TransmitReceive_IT(&hspi1, send_data, data_out_buffer, 3);

    // Start non-blocking transmit+receive
    return status;
}




void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if(hspi->Instance == SPI1)
    {
    	disable_slave();
    }
}

// SPI callback for TX/RX complete
void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == hspi1.Instance)
    {
        // Combine received bytes into 16-bit value
        data_out = (data_out_buffer[1] << 8) | data_out_buffer[2];

        // Pull CS high
        disable_slave();

        // Set flag
        flag_read_done = 1;
    }
}

