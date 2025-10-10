
/*
 * mainAPI.h
 *
 *  Created on: Oct 8, 2025
 *      Author: Luong Huu Phuc
 */
#ifdef __cplusplus
extern "C" {
#endif //__cplusplus

#include "mainAPI.h"
#include "main.h"
#include "thread_basic.h"
#include "thread_with_param.h"
#include "semaphore_basic.h"
#include "mutex_basic.h"
#include "message_queue.h"
#include "timer_basic.h"
#include "memory_pool.h"
#include "mail_queue.h"

void allCMSISRTOS_V1_TaskRunTime(void const *pvParameters){
	UART_LOG("allCMSISRTOS_V1_TaskRunTime() started !");

	// Dinh nghia & khoi tao Thread Basic
	osThreadDef(ThreadBasic, ThreadBasicTask, osPriorityNormal, 1, 128);
	ThreadBasicTaskId = osThreadCreate(osThread(ThreadBasic), NULL);
	THREADCHECK(ThreadBasicTaskId, ThreadBasic);

	// Dinh nghia & khoi tao Thread with Param
	char *msg = "Hello CMSIS-V1";
	osThreadDef(ThreadWithParam, ThreadWithParamTask, osPriorityBelowNormal, 1, 128);
	ThreadWithParamTaskId = osThreadCreate(osThread(ThreadWithParam), msg);
	THREADCHECK(ThreadWithParamTaskId, ThreadWithParam);

	// Dinh nghia & khoi tao Semaphore Basic
	osThreadDef(SemaphoreBasicProducer, SemaphoreBasic_Producer, osPriorityNormal, 1, 128);
	osThreadDef(SemaphoreBasicConsumer, SemaphoreBasic_Comsumer, osPriorityNormal, 1, 128);
	SemaphoreBasicProducerId = osThreadCreate(osThread(SemaphoreBasicProducer), NULL);
	SemaphoreBasicConsumerId = osThreadCreate(osThread(SemaphoreBasicConsumer), NULL);
	THREADCHECK(SemaphoreBasicProducerId, SemaphoreBasicProducer);
	THREADCHECK(SemaphoreBasicConsumerId, SemaphoreBasicConsumer);


	// Dinh nghia & khoi tao Mutex Basic
	osThreadDef(MutexBasic1, MutexBasicTask1, osPriorityNormal, 1, 128);
	osThreadDef(MutexBasic2, MutexBasicTask2, osPriorityNormal, 1, 128);
	MutexBasicTask1Id = osThreadCreate(osThread(MutexBasic1), NULL);
	MutexBasicTask2Id = osThreadCreate(osThread(MutexBasic2), NULL);
	THREADCHECK(MutexBasicTask1Id, MutexBasic1);
	THREADCHECK(MutexBasicTask2Id, MutexBasic2);

	// Dinh nghia & khoi tao Message Queue
	osThreadDef(MessageQueueSender, MessageQueueSenderTask, osPriorityNormal, 1, 128);
	osThreadDef(MessageQueueReceiver, MessageQueueReceiverTask, osPriorityNormal, 1, 128);
	MessageQueueSenderId = osThreadCreate(osThread(MessageQueueSender), NULL);
	MessageQueueReceiverId = osThreadCreate(osThread(MessageQueueReceiver), NULL);
	THREADCHECK(MessageQueueSenderId, MessageQueueSender);
	THREADCHECK(MessageQueueReceiverId, MessageQueueReceiver);

	// Dinh nghia & khoi tao Timer Basic
	osTimerStart(tim_id, 1000); //Trigger moi 1s

	// Dinh nghia & khoi tao Memory Pools
	osThreadDef(MemoryPool, MemoryPoolTask, osPriorityNormal, 1, 256);
	MemoryPoolTaskId = osThreadCreate(osThread(MemoryPool), NULL);
	THREADCHECK(MemoryPoolTaskId, MemoryPool);


	// Dinh nghia & khoi tao Mail Queue
	osThreadDef(MailQueueSender, MailQueueSenderTask, osPriorityNormal, 1, 128);
	osThreadDef(MailQueueReceiver, MailQueueReceiverTask, osPriorityNormal, 1, 128);
	MailQueueSenderTaskId = osThreadCreate(osThread(MailQueueSender), NULL);
	MailQueueReceiverTaskId = osThreadCreate(osThread(MailQueueReceiver), NULL);
	THREADCHECK(MailQueueSenderTaskId, MailQueueSender);
	THREADCHECK(MailQueueReceiverTaskId, MailQueueReceiver);

	osDelay(10);
}

#ifdef __cplusplus
}
#endif // __cplusplus
