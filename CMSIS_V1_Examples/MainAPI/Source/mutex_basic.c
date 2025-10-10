/*
 * mutex_basic.c
 *
 *  Created on: Oct 9, 2025
 *      Author: ADMIN
 */

#include "main.h"
#include "cmsis_os.h"
#include "mutex_basic.h"

// Dinh nghia o day
osThreadId MutexBasicTask1Id = NULL;
osThreadId MutexBasicTask2Id = NULL;

osMutexId mutex_id;

EXTERNC void MutexBasicTask1(void const *argument){
	while(1){
		if(osMutexWait(mutex_id, osWaitForever) == osOK){
			printf("Task1 running !\r\n");
			UART_LOG("Task1 running !");
			osDelay(500);
			osMutexRelease(mutex_id);
		}
	}
}

EXTERNC void MutexBasicTask2(void const *argument){
	while(1){
		if(osMutexWait(mutex_id, osWaitForever) == osOK){
			printf("Task2 running !\r\n");
			UART_LOG("Task2 running !");
			osDelay(500);
			osMutexRelease(mutex_id);
		}
	}
}
