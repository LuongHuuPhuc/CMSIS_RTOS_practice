/*
 * thread_basic.c
 *
 *  Created on: Oct 8, 2025
 *      Author: ADMIN
 */
#include "main.h"
#include "cmsis_os.h"
#include "thread_basic.h"

// Dinh nghia o day
osThreadId ThreadBasicTaskId = NULL; //osThreadId la typedef cua TaskHandle_t

EXTERNC void ThreadBasicTask(void const *pvParameters){
	while(1){
		HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
		printf("LED Toggle\r\n");
		UART_LOG("LED Toggle");
		osDelay(500); //FreeRTOS la vTaskDelay()
	}
}
