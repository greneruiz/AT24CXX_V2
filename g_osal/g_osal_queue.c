/**
 * ===================================================================
 *  File Name: g_osal_queue.h
 *  Type     : C source file
 *  Purpose  : Operating System Abstraction Layer
 *  Version  : 1.0
 * ===================================================================
 *  Description
 *		* OSAL wrapper for RTOS queue features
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
#include "queue.h"
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif



/**
 * ===================================================================
 * @brief	Function definitions
 * ===================================================================
 */

/**
 * @brief	Create a queue.
 * 			Example: G_OSAL_QueueHandle myQueue = G_OSAL_CreateQueue( queueDepth, itemSize );
 * @param	queueDepth	Maximum number of items that the queue could hold
 * @param	itemSize	Byte-size of an individual item
 * @return	G_OSAL_QueueHandle queue handle object if sucessful
 * @return	NULL if failed
 * 
 */
G_OSAL_QueueHandle G_OSAL_CreateQueue( uint32_t queueDepth, uint32_t itemSize )
{
// #if defined( FreeRTOS )
	return (G_OSAL_QueueHandle)xQueueCreate( (UBaseType_t)queueDepth, (UBaseType_t)itemSize );
// #elsif defined( POSIX )
// #elsif defined( Zephyr )
// #endif
}


/**
 * @brief	Deletes a queue
 * @param	handle	G_OSAL_QueueHandle queue handle object
 * 
 */
void G_OSAL_DeleteQueue( G_OSAL_QueueHandle handle )
{
//#if defined( FreeRTOS )
	vQueueDelete( (QueueHandle_t)handle );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif	
}


/**
 * @brief	Send an item to the queue pointed by the handle.
 * @param	handle	G_OSAL_SendToQueue queue handle object
 * @param	itemToSend	Pointer to the item to send
 * @param	wait_ticks	Maximum tick count the task should remain in the Blocked state to wait
 * 						for the queue to have slot for the item being sent, if the queue was full
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_OSAL_SendToQueue( G_OSAL_QueueHandle handle, const void * itemToSend, uint32_t wait_ticks )
{
//#if defined( FreeRTOS )
	return (ReturnType)xQueueSend( (QueueHandle_t)handle, itemToSend, (TickType_t)wait_ticks );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif	
}


/**
 * @brief	Send an item to the queue pointed by the handle, from an ISR.
 * @param	handle	G_OSAL_SendToQueue queue handle object
 * @param	itemToSend	Pointer to the item to send
 * @param	higherPriorityTaskWoken If calling this function causes a higher-priority 
 * 					task to leave the Blocked state, then internally this will be set
 * 					to 0x01
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_OSAL_SendToQueueFromISR( G_OSAL_QueueHandle handle, const void * itemToSend, uint32_t * higherPriorityTaskWoken )
{
//#if defined( FreeRTOS )
	return (ReturnType)xQueueSendFromISR( (QueueHandle_t)handle, itemToSend, (BaseType_t *)higherPriorityTaskWoken );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif	
}


/**
 * @brief	Take an item from the queue pointed by the handle.
 * @param	handle	G_OSAL_SendToQueue queue handle object
 * @param	rcvBuffer	Pointer to the memory location that will receive the item
 * @param	wait_ticks	Maximum tick count the task should remain in the Blocked state to wait
 * 						for the queue to have an available item, if the queue was empty
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_OSAL_TakeFromQueue( G_OSAL_QueueHandle handle, void * rcvBuffer, uint32_t wait_ticks )
{
//#if defined( FreeRTOS )
	return (ReturnType)xQueueReceive( (QueueHandle_t)handle, rcvBuffer, (TickType_t)wait_ticks );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif	
}


/**
 * @brief	Take an item from the queue pointed by the handle, from an ISR.
 * @param	handle	G_OSAL_SendToQueue queue handle object
 * @param	rcvBuffer	Pointer to the memory location that will receive the item
 * @param	higherPriorityTaskWoken If calling this function causes a higher-priority 
 * 					task to leave the Blocked state, then internally this will be set
 * 					to 0x01
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_OSAL_TakeFromQueueFromISR( G_OSAL_QueueHandle handle, void * rcvBuffer, uint32_t * higherPriorityTaskWoken )
{
//#if defined( FreeRTOS )
	return (ReturnType)xQueueReceiveFromISR( (QueueHandle_t)handle, rcvBuffer, (BaseType_t *)higherPriorityTaskWoken );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif	
}


