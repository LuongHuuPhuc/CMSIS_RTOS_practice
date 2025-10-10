/*
 * mail_queue.h
 *
 *  Created on: Oct 9, 2025
 *      Author: ADMIN
 */

#ifndef INCLUDE_MAIL_QUEUE_H_
#define INCLUDE_MAIL_QUEUE_H_

#pragma once

#ifdef __cplusplus
	#define EXTERNC extern "C"
#else
	#define EXTERNC
#endif //__cplusplus

#include "main.h"
#include "cmsis_os.h"

typedef struct {
	uint8_t id;
	float voltage;
} MailQ_data_t;

// Khai bao kieu struct cho main.c
extern MailQ_data_t mailq;

// Khai bao extern task ID cho thread
extern osThreadId MailQueueSenderTaskId;
extern osThreadId MailQueueReceiverTaskId;

EXTERNC void MailQueueSenderTask(void const *argument);
EXTERNC void MailQueueReceiverTask(void const *argument);

#endif /* INCLUDE_MAIL_QUEUE_H_ */
