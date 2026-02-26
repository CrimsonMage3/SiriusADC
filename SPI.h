/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __SPI_H
#define __SPI_H

#include "main.h"

#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_spi.h"

extern SPI_HandleTypeDef hspi1;

extern uint8_t data_out_buffer[3];
extern uint16_t data_out;
extern uint8_t flag_read_done;

HAL_StatusTypeDef  spi_write(uint8_t adress, uint16_t value);
HAL_StatusTypeDef spi_read(SPI_HandleTypeDef *hspi, uint8_t adress);

#endif /* __MAIN_H */
