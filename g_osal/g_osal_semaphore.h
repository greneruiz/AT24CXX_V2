/**
 * ===================================================================
 *  File Name: g_osal_semaphore.h
 *  Type     : C header file
 *  Purpose  : Operating System Abstraction Layer
 *  Version  : 1.0
 * ===================================================================
 *  Description
 *		* OSAL wrapper for RTOS semaphore features
 *
 * ===================================================================
 *  Revision History
 *  Version/Date : v1.0 / 2026-Feb-22 / G.RUIZ
 * 		* Initial release
 * ===================================================================
 */


#ifndef __G_OSAL_SEMAPHORE_H__
#define __G_OSAL_SEMAPHORE_H__

/**
 * ===================================================================
 * @brief	Type definitions
 * ===================================================================
 */

 /** Type forward-declaration for opaque semaphore handle */
typedef void * G_OSAL_SemaphoreHandle; 


/** Enumeration for semaphore types */
typedef enum
{
	SEMAPHORE_TYPE_MUTEX,
	SEMAPHORE_TYPE_MUTEX_RECURSIVE,
	SEMAPHORE_TYPE_BINARY,
	SEMAPHORE_TYPE_COUNTING
} G_OSAL_SemaphoreType;




/**
 * ===================================================================
 * @brief	Function declarations
 * ===================================================================
 */

/**
 * @brief	Create a semaphore (binary, mutex, or recursive mutex) and return its handle object.
 * 			Example: G_OSAL_SemaphoreHandle myMutex = G_HAL_CreateSemaphore( SEMAPHORE_TYPE_MUTEX );
 * @param	type	G_OSAL_SemaphoreType
 * @return	G_OSAL_SemaphoreHandle semaphore handle object if sucessful
 * @return	NULL if failed
 * 
 */
G_OSAL_SemaphoreHandle G_OSAL_CreateSemaphore( G_OSAL_SemaphoreType type );


/**
 * @brief	Create a counting semaphore.
 * 			Example: G_OSAL_SemaphoreHandle mySmp = G_HAL_CreateCountingSemaphore( maxCount, startCount );
 * @param	maxCount	Maximum count value which the semaphore could be given
 * @param	startCount	Count assigned to the semaphore upon creation
 * @return	G_OSAL_SemaphoreHandle semaphore handle object if sucessful
 * @return	NULL if failed
 * 
 */
G_OSAL_SemaphoreHandle G_OSAL_CreateCountingSemaphore( uint32_t maxCount, uint32_t startCount );


/**
 * @brief	Return the count of a semaphore
 * @param	handle	G_OSAL_SemaphoreHandle semaphore handle object
 * @return	uint32_t count of the semaphore
 * 
 */
uint32_t G_OSAL_GetSemaphoreCount( G_OSAL_SemaphoreHandle handle );


/**
 * @brief	Deletes a semaphore
 * @param	handle	G_OSAL_SemaphoreHandle semaphore handle object
 * 
 */
void G_OSAL_DeleteSemaphore( G_OSAL_SemaphoreHandle handle );


/**
 * @brief	Releases a previously taken semaphore.
 * @param	handle	G_OSAL_SemaphoreHandle semaphore handle object
 * @param	type	G_OSAL_SemaphoreType of the semaphore
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_OSAL_GiveSemaphore( G_OSAL_SemaphoreHandle handle, G_OSAL_SemaphoreType type );


/**
 * @brief	Release a previously taken semaphore from an ISR
 * @param	handle	G_OSAL_SemaphoreHandle semaphore handle object
 * @param	higherPriorityTaskWoken If calling this function causes a higher-priority 
 * 					task to leave the Blocked state, then internally this will be set
 * 					to 0x01
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_OSAL_GiveSemaphoreFromISR( G_OSAL_SemaphoreHandle handle, uint32_t * higherPriorityTaskWoken );


/**
 * @brief	Take the semaphore, if available
 * @param	handle	G_OSAL_SemaphoreHandle semaphore handle object
 * @param	type	G_OSAL_SemaphoreType
 * @param	wait_ticks	Maximum tick count the task should remain in the Blocked state
 * 						to wait for the semaphore to become available.
 * @return	0x00 (FAIL)
 * @param	0x01 (PASS)
 * 
 */
ReturnType G_OSAL_TakeSemaphore( G_OSAL_SemaphoreHandle handle, G_OSAL_SemaphoreType type, uint32_t wait_ticks );


/**
 * @brief	Take the semaphore if available, from an ISR
 * @param	handle	G_OSAL_SemaphoreHandle semaphore handle object
 * @param	higherPriorityTaskWoken If calling this function causes a higher-priority 
 * 					task to leave the Blocked state, then internally this will be set
 * 					to 0x01
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_OSAL_TakeSemaphoreFromISR( G_OSAL_SemaphoreHandle handle, uint32_t * higherPriorityTaskWoken );




#endif /*__G_OSAL_SEMAPHORE_H__*/