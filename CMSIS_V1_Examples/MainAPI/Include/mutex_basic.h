/*
 * mutex_basic.h
 *
 *  Created on: Oct 8, 2025
 *      Author: ADMIN
 */

#ifndef INCLUDE_MUTEX_BASIC_H_
#define INCLUDE_MUTEX_BASIC_H_

#pragma once

#ifdef __cplusplus
	#define EXTERNC extern "C"
#else
	#define EXTERNC
#endif //__cplusplus

#include "main.h"
#include "cmsis_os.h"

extern osThreadId MutexBasicTask1Id;
extern osThreadId MutexBasicTask2Id;

EXTERNC void MutexBasicTask1(void const *argument);
EXTERNC void MutexBasicTask2(void const *argument);

#endif /* INCLUDE_MUTEX_BASIC_H_ */
