/*
 * timer_basic.c
 *
 *  Created on: Oct 9, 2025
 *      Author: ADMIN
 */

#include "main.h"
#include "cmsis_os.h"
#include "timer_basic.h"

// Dinh nghia o day
osThreadId TimerBasicId = NULL;
osTimerId tim_id;

EXTERNC void TimerCallback(void const *pvParameters){
	UART_LOG("Timer fired !");
}


