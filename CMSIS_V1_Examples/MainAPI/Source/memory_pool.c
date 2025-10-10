/*
 * event_flags.c
 *
 *  Created on: Oct 9, 2025
 *      Author: ADMIN
 */

#include <memory_pool.h>
#include "main.h"
#include "cmsis_os.h"

// Dinh nghia o day
osThreadId MemoryPoolTaskId = NULL;
osPoolId pool_id;

Pool_data_t pool;

EXTERNC void MemoryPoolTask(void const *argument){
	if(pool_id == NULL){
		printf("Pool Memory create failed !");
		UART_LOG("Pool Memory create failed !");
		return;
	}

	while(1){
		//Cap phat 1 block nho tu Pool
		Pool_data_t *pool_local = osPoolAlloc(pool_id);
		if(pool_local != NULL){
			pool_local->id = osKernelSysTick() % 100;
			pool_local->value = 25.0f + (float)(pool_local->id % 10);

			printf("Pool Memory id:%d, value:%.3f", pool_local->id, pool_local->value);
			UART_LOG("Pool Memory id:%d, value:%.3f", pool_local->id, pool_local->value);

			//Giai phong block
			osPoolFree(pool_id, pool_local);
		}
		osDelay(1000);
	}
}
