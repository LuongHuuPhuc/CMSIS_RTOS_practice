/*
 * thread_basic.c
 *
 *  Created on: Oct 8, 2025
 *      Author: ADMIN
 */

#include "main.h"
#include "cmsis_os.h"
#include "semaphore_basic.h"

// Dinh nghia o day
osThreadId SemaphoreBasicProducerId = NULL; //osThreadId la typedef cua TaskHandle_t
osThreadId SemaphoreBasicConsumerId = NULL; //osThreadId la typedef cua TaskHandle_t

osSemaphoreId sem_id;

EXTERNC void SemaphoreBasic_Producer(void const *pvParameters){
	while(1){
		osDelay(1000);
		printf("Semaphore Release !\r\n");
		UART_LOG("Semaphore Release !");
		osSemaphoreRelease(sem_id);
	}
}

EXTERNC void SemaphoreBasic_Comsumer(void const *pvParameters){
	while(1){
		if(osSemaphoreWait(sem_id, osWaitForever) == osOK){
			printf("Got Semaphore !");
			UART_LOG("Got Semaphore !");
		}
	}
}
