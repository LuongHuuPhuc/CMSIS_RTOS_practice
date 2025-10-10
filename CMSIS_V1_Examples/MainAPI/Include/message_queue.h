/*
 * message_queue.h
 *
 *  Created on: Oct 8, 2025
 *      Author: ADMIN
 */

#ifndef INCLUDE_MESSAGE_QUEUE_H_
#define INCLUDE_MESSAGE_QUEUE_H_

#pragma once

#ifdef __cplusplus
	#define EXTERNC extern "C"
#else
	#define EXTERNC
#endif //__cplusplus

typedef struct {
	uint8_t id;
	uint16_t value;
} MessageQ_t;

extern MessageQ_t msg;
extern osThreadId MessageQueueSenderId;
extern osThreadId MessageQueueReceiverId;

EXTERNC void MessageQueueSenderTask(void const *pvParameter);
EXTERNC void MessageQueueReceiverTask(void const *pvParameter);

#endif /* INCLUDE_MESSAGE_QUEUE_H_ */
