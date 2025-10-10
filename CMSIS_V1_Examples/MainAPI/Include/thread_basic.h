/*
 * thread_basic.h
 *
 *  Created on: Oct 8, 2025
 *      Author: ADMIN
 */

#ifndef INCLUDE_THREAD_BASIC_H_
#define INCLUDE_THREAD_BASIC_H_

#pragma once

#ifdef __cplusplus
	#define EXTERNC extern "C"
#else
	#define EXTERNC
#endif //__cplusplus


#include "main.h"
#include "cmsis_os.h"

extern osThreadId ThreadBasicTaskId;

EXTERNC void ThreadBasicTask(void const *pvParameters);

#endif /* INCLUDE_THREAD_BASIC_H_ */
