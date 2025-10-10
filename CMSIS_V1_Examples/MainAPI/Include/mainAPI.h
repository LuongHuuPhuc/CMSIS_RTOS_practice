/*
 * mainAPI.h
 *
 *  Created on: Oct 8, 2025
 *      Author: Luong Huu Phuc
 */

#pragma once

#ifndef INCLUDE_MAINAPI_H_
#define INCLUDE_MAINAPI_H_

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

#include <stdio.h>
#include "main.h"
#include "cmsis_os.h" // CMSIS_V1 RTOS
#include "thread_basic.h"
#include "thread_with_param.h"
#include "semaphore_basic.h"
#include "mutex_basic.h"
#include "message_queue.h"
#include "timer_basic.h"
#include "memory_pool.h"
#include "mail_queue.h"

// # (Stringizing - Chuoi hoa): toan tu dung de chuoi hoa mot macro argument thanh 1 chuoi ky tu duoc bao quanh boi ".."
// ## (Token-pasting operator): toan tu noi chuoi duoc dung de ghep 2 token thanh mot token duy nhat trong qua trinh tien xu ly

// Logging macro for task context
#if defined(CMSIS_V2)
	#include "cmsis_o2.h"
	#define LOG_TASK(fmt, ...)\
		printf("[%s]" fmt "\n", osThreadGetName(osThreadGetId()), ##__VA_ARGS__)

#elif defined(CMSIS_V1)
	#include "cmsis_os.h"
	#define LOG_TASK(fmt, ...) \
		printf("[%s]" fmt "\n", pcTaskGetTaskName(osThreadGetId()), ##__VA_ARGS__)

#else
	#define LOG_TASK(fmt, ...) \
		printf("[%s]" fmt "\n", pcTaskGetTaskName(NULL), ##__VA_ARGS__)
#endif //ENABLE_LOG_TASK

// MACRO kiem tra Thread
#define THREADCHECK(ThreadId, ThreadName) do {\
	if((ThreadId) == NULL){\
		UART_LOG("[ERROR] [%s:%d] Create thread failed: %s\r\n", __FILE__, __LINE__, #ThreadName); \
		configASSERT(0); \
	} else {\
		UART_LOG("[OK] Create thread %s successfully (heap left: %lu bytes)\r\n", #ThreadName, (unsigned long)xPortGetFreeHeapSize()); \
	} \
} while(0)

//MACRO kiem tra Thread tao ra co hop le khong. Neu loi -> In ra thong tin heap/stack va dung chuong trinh
#define THREADCHECK_FULL(ThreadId, ThreadName) do {\
	if((ThreadId) == NULL){ \
		UART_LOG("\r\n[ERROR] Thread create FAILED: %s\r\n", #ThreadName); \
		UART_LOG(" -> Free Heap: %lu bytesr\r\n", (unsigned long)xPortGetFreeHeapSize()); \
		UART_LOG(" -> Min Ever Free Heap: %lu bytes\r\n", (unsigned long)xPortGetMinimumEverFreeHeapSize()); \
		UART_LOG(" -> Total Tasks: %u \r\n", (unsigned int)uxTaskGetNumberOfTasks()); \
		UART_LOG(" -> System Halted.\r\n\\r\n"); \
		taskDISABLE_INTERRUPTS(); \
		for(;;); \
	else{\
		UART_LOG("[OK] Thread created %s (heap free: %lu bytes)\r\n", #ThreadName, (unsigned long)xPortGetFreeHeapSize()); \
	} \
} while(0)

// Khai bao extern cac kieu du lieu id handle trong CMSIS-RTOS
extern osMutexId mutex_id;
extern osSemaphoreId sem_id;
extern osMessageQId msgQueue;
extern osTimerId tim_id;
extern osPoolId pool_id;
extern osMailQId mailq_id;

/**
 * @brief Ham thuc thi toan bo API demo
 */
void allCMSISRTOS_V1_TaskRunTime(void const *pvParameters);


#ifdef __cplusplus
}
#endif //__cpluslus

#endif /* INCLUDE_MAINAPI_H_ */
