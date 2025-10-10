/*
 * mail_queue.h
 *
 *  Created on: Oct 9, 2025
 *      Author: ADMIN
 */
#include "main.h"
#include "cmsis_os.h"
#include "mail_queue.h"

// Dinh nghia o day
osThreadId MailQueueSenderTaskId = NULL;
osThreadId MailQueueReceiverTaskId = NULL;
osMailQId mailq_id; //Kieu du lieu ID cho doi tuong

MailQ_data_t mailq;

// Task gui du lieu
EXTERNC void MailQueueSenderTask(void const *argument){
	static uint8_t counter = 0;

	while(1){
		MailQ_data_t *mailq_local = osMailAlloc(mailq_id, osWaitForever); // Ban chat osMailAlloc su dung ham osPoolAlloc()
		if(mailq_local != NULL){
			mailq_local->id = counter++;
			mailq_local->voltage = 3.3f + (mailq_local->id % 2) * 0.1f;
			osMailPut(mailq_id, mailq_local);

			printf("Send Mail with id:%d, voltage:%.3f\r\n", mailq_local->id, mailq_local->voltage);
			UART_LOG("Send Mail with id:%d, voltage:%.3f", mailq_local->id, mailq_local->voltage);
		}
		osDelay(500);
	}
}

EXTERNC void MailQueueReceiverTask(void const *argument){
	osEvent evt;
	while(1){
		evt = osMailGet(mailq_id, osWaitForever);
		if(evt.status == osEventMail){
			MailQ_data_t *mailq_local = (MailQ_data_t*)evt.value.p;

			printf("Got Mail with id: %d, voltage: %.3f\r\n", mailq_local->id, mailq_local->voltage);
			UART_LOG("Got Mail with id: %d, voltage: %.3f", mailq_local->id, mailq_local->voltage);
			osMailFree(mailq_id, mailq_local);
		}
	}
}
