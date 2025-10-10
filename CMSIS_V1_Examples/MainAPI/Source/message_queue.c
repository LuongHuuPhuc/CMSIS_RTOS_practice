/*
 * message_queue.c
 *
 *  Created on: Oct 9, 2025
 *      Author: ADMIN
 */

#include "main.h"
#include "cmsis_os.h"
#include "message_queue.h"

// Dinh nghia o day
osThreadId MessageQueueSenderId = NULL;
osThreadId MessageQueueReceiverId = NULL;

osMessageQId msgQueue;
MessageQ_t msg;

EXTERNC void MessageQueueSenderTask(void const *pvParameter){
	MessageQ_t Sendmsg;
	while(1){
		Sendmsg.id = 1;
		Sendmsg.value++;
		osMessagePut(msgQueue, (uint32_t)&msg, osWaitForever);

		printf("Message Send with id:%d, value: %d\r\n", Sendmsg.id, Sendmsg.value);
		UART_LOG("Message Send with id:%d, value: %d", Sendmsg.id, Sendmsg.value);

		osDelay(1000);
	}
}

EXTERNC void MessageQueueReceiverTask(void const *pvParameter){
	osEvent evt;
	while(1){
		evt = osMessageGet(msgQueue, osWaitForever);
		if(evt.status ==  osEventMessage){
			MessageQ_t *Recmsg = evt.value.p;

			printf("Message Receive id: %d, value: %d\r\n", Recmsg->id, Recmsg->value);
			UART_LOG("Message Receive id: %d, value: %d", Recmsg->id, Recmsg->value);
		}
	}
}
