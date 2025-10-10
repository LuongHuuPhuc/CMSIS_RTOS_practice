/*
 * semaphore_basic.h
 *
 *  Created on: Oct 8, 2025
 *      Author: ADMIN
 */

#ifndef INCLUDE_SEMAPHORE_BASIC_H_
#define INCLUDE_SEMAPHORE_BASIC_H_

#pragma once

#ifdef __cplusplus
	#define EXTERNC extern "C"
#else
	#define EXTERNC
#endif //__cplusplus

#include "main.h"
#include "cmsis_os.h"

extern osThreadId SemaphoreBasicProducerId;
extern osThreadId SemaphoreBasicConsumerId;

EXTERNC void SemaphoreBasic_Producer(void const *pvParameters);
EXTERNC void SemaphoreBasic_Comsumer(void const *pvParameters);

#endif /* INCLUDE_SEMAPHORE_BASIC_H_ */
