/*
 * thread_basic.c
 *
 *  Created on: Oct 8, 2025
 *      Author: ADMIN
 */
#include "main.h"
#include "cmsis_os.h"
#include "thread_with_param.h"

// Dinh nghia o day
osThreadId ThreadWithParamTaskId = NULL; //osThreadId la typedef cua TaskHandle_t

EXTERNC void ThreadWithParamTask(void const *pvParameters){
	char *msg = (char*)pvParameters;
	while(1){
		printf("%s\n", msg);
		UART_LOG("%s", msg);
		osDelay(1000); //FreeRTOS la vTaskDelay()
	}
}
