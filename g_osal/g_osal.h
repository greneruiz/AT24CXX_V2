/**
 * ===================================================================
 *  File Name: g_osal.h
 *  Type     : C header file
 *  Purpose  : Operating System Abstraction Layer
 *  Version  : 1.0
 * ===================================================================
 *  Description
 *
 * ===================================================================
 *  Revision History
 *  Version/Date : v1.0 / 2026-Feb-22 / G.RUIZ
 * 		* Initial release
 * ===================================================================
 */


 #ifndef __G_OSAL_H__
#define __G_OSAL_H__

#include <stdint.h>

#include "g_hal_def.h"
#include "g_osal_task.h"

/**
 * @brief	Enable or disable RTOS features here to manage project size
 * 			by commenting/uncommenting its respective #define switch.
 * 
 */
#define RTOS_ENABLE_SEMAPHORE
#define RTOS_ENABLE_QUEUE
// #define RTOS_ENABLE_SWTIMER
// #define RTOS_ENABLE_EVENTGROUPS
// #define RTOS_ENABLE_STREAMBUFFER


#ifdef RTOS_ENABLE_SEMAPHORE
	#include "g_osal_semaphore.h"
#endif

#ifdef RTOS_ENABLE_QUEUE
	#include "g_osal_queue.h"
#endif




#endif /*__G_OSAL_H__*/