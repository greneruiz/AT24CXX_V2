/**
 * ===================================================================
 *  File Name: g_osal_semaphore.c
 *  Type     : C source file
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


#include "g_osal.h"

/* Kernel files */
//#if defined( FreeRTOS )
#include "FreeRTOS.h"
#include "semphr.h"
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif


/**
 * @brief	Create a semaphore (binary, mutex, or recursive mutex) and return its handle object.
 * 			Example: G_OSAL_SemaphoreHandle myMutex = G_HAL_CreateSemaphore( SEMAPHORE_TYPE_MUTEX );
 * @param	type	G_OSAL_SemaphoreType
 * @return	G_OSAL_SemaphoreHandle semaphore handle object if sucessful
 * @return	NULL if failed
 * 
 */
G_OSAL_SemaphoreHandle G_OSAL_CreateSemaphore( G_OSAL_SemaphoreType type )
{
	G_OSAL_SemaphoreHandle _handle;

//#if defined( FreeRTOS )
	switch( type )
	{
		case SEMAPHORE_TYPE_MUTEX:				_handle = (G_OSAL_SemaphoreHandle)xSemaphoreCreateMutex();	break;
		case SEMAPHORE_TYPE_MUTEX_RECURSIVE:	_handle = (G_OSAL_SemaphoreHandle)xSemaphoreCreateRecursiveMutex();	break;
		case SEMAPHORE_TYPE_BINARY:				_handle = (G_OSAL_SemaphoreHandle)xSemaphoreCreateBinary();	break;
		case SEMAPHORE_TYPE_COUNTING:
		default: return NULL;
	};

//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif

	return _handle;
}


/**
 * @brief	Create a counting semaphore.
 * 			Example: G_OSAL_SemaphoreHandle mySmp = G_HAL_CreateCountingSemaphore( maxCount, startCount );
 * @param	maxCount	Maximum count value which the semaphore could be given
 * @param	startCount	Count assigned to the semaphore upon creation
 * @return	G_OSAL_SemaphoreHandle semaphore handle object if sucessful
 * @return	NULL if failed
 * 
 */
G_OSAL_SemaphoreHandle G_OSAL_CreateCountingSemaphore( uint32_t maxCount, uint32_t startCount )
{
//#if defined( FreeRTOS )
	return (G_OSAL_SemaphoreHandle)xSemaphoreCreateCounting( (UBaseType_t)maxCount, (UBaseType_t)startCount );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif
}


/**
 * @brief	Deletes a semaphore
 * @param	handle	G_OSAL_SemaphoreHandle semaphore handle object
 * 
 */
void G_OSAL_DeleteSemaphore( G_OSAL_SemaphoreHandle handle )
{
//#if defined( FreeRTOS )
	vSemaphoreDelete( (SemaphoreHandle_t)handle );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif	
}


/**
 * @brief	Return the count of a semaphore
 * @param	handle	G_OSAL_SemaphoreHandle semaphore handle object
 * @return	uint32_t count of the semaphore
 * 
 */
uint32_t G_OSAL_GetSemaphoreCount( G_OSAL_SemaphoreHandle handle )
{
//#if defined( FreeRTOS )
	return (uint32_t)uxSemaphoreGetCount( (SemaphoreHandle_t)handle );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif
}


/**
 * @brief	Releases a previously taken semaphore.
 * @param	handle	G_OSAL_SemaphoreHandle semaphore handle object
 * @param	type	G_OSAL_SemaphoreType of the semaphore
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_OSAL_GiveSemaphore( G_OSAL_SemaphoreHandle handle, G_OSAL_SemaphoreType type )
{
//#if defined( FreeRTOS )
	if( type == SEMAPHORE_TYPE_MUTEX_RECURSIVE )
		return (ReturnType)xSemaphoreGiveRecursive( (SemaphoreHandle_t)handle );
	else
		return (ReturnType)xSemaphoreGive( (SemaphoreHandle_t)handle );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif
}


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
ReturnType G_OSAL_GiveSemaphoreFromISR( G_OSAL_SemaphoreHandle handle, uint32_t * higherPriorityTaskWoken )
{
//#if defined( FreeRTOS )
	return (ReturnType)xSemaphoreGiveFromISR( (SemaphoreHandle_t)handle, (BaseType_t *)higherPriorityTaskWoken );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif
}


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
ReturnType G_OSAL_TakeSemaphore( G_OSAL_SemaphoreHandle handle, G_OSAL_SemaphoreType type, uint32_t wait_ticks )
{
//#if defined( FreeRTOS )
	if( type == SEMAPHORE_TYPE_MUTEX_RECURSIVE )
		return (ReturnType)xSemaphoreTakeRecursive( (SemaphoreHandle_t)handle, (TickType_t)wait_ticks );
	else
		return (ReturnType)xSemaphoreTake( (SemaphoreHandle_t)handle, (TickType_t)wait_ticks );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif
}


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
ReturnType G_OSAL_TakeSemaphoreFromISR( G_OSAL_SemaphoreHandle handle, uint32_t * higherPriorityTaskWoken )
{
//#if defined( FreeRTOS )
	return (ReturnType)xSemaphoreTakeFromISR( (SemaphoreHandle_t)handle, (BaseType_t *)higherPriorityTaskWoken );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif
}