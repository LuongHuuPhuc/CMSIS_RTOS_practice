/*
 * @file memory_pool.h
 *
 *  Created on: Oct 8, 2025
 *  @author: ADMIN
 */

#ifndef INCLUDE_MEMORY_POOL_H_
#define INCLUDE_MEMORY_POOL_H_

#pragma once

#ifdef __cplusplus
	#define EXTERNC extern "C"
#else
	#define EXTERNC
#endif //__cplusplus

#include "main.h"
#include "cmsis_os.h"

/**
 * @brief osPool - "Memory Pool"
 * @note - Muc dich: Cung cap mot tap hop vung nho tinh (fixed-size block) de ban cap phat va thu hoi bo nho an toan trong RTOS
 * ma khong can dung `malloc()`
 * \note - Cach hoat dong: Khi ban khai bao `osPoolDef(myPool, n, type);` -> RTOS se tao ra mot bo nho tinh chua n phan tu, moi phan tu
 * co kieu type. Khi ban can goi 1 phan tu -> goi `osPoolAlloc()`. Khi dung xong -> goi `osPoolFree()`
 *
 */
typedef struct {
	uint8_t id;
	float value;
}Pool_data_t;

extern Pool_data_t pool;
extern osThreadId MemoryPoolTaskId;

EXTERNC void MemoryPoolTask(void const *argument);

#endif /* INCLUDE_MEMORY_POOL_H_ */
