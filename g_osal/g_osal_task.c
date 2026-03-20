/**
 * ===================================================================
 *  File Name: g_osal_task.c
 *  Type     : C source file
 *  Purpose  : Operating System Abstraction Layer
 *  Version  : 1.0
 * ===================================================================
 *  Description
 *		* OSAL wrapper for RTOS task features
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
#include "task.h"
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif


/**
 * ===================================================================
 * @brief	Function definitions
 * ===================================================================
 */

/**
 * @brief	Creates a task.
 * @param	function	G_OSAL_Task pointer to the task function
 * @param	handle		Pointer to G_OSAL_TaskHandle
 * @param	attributes	Constant G_OSAL_TaskAttributes containing the function's attributes
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_OSAL_CreateTask( G_OSAL_Task function, G_OSAL_TaskHandle * handle, const G_OSAL_TaskAttributes * attributes )
{
	if( function == NULL || handle == NULL || attributes == NULL )
		return FAIL;

//#if defined( FreeRTOS )
	return ( xTaskCreate( (TaskFunction_t)function,
						attributes->taskName,
						attributes->stackSize,
						attributes->param,
						attributes->priority,
						(TaskHandle_t *)handle
			) == pdPASS ? PASS : FAIL );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif
}


/**
 * @brief	Deletes a task handled by G_OSAL_TaskHandle.
 * @param	handle		Pointer to G_OSAL_TaskHandle
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
void G_OSAL_DeleteTask( G_OSAL_TaskHandle handle )
{
//#if defined( FreeRTOS )
	vTaskDelete( (TaskHandle_t)handle );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif
}


/**
 * @brief	Start the RTOS scheduler.
 *
 */
void G_OSAL_StartScheduler( void )
{
//#if defined( FreeRTOS )
	vTaskStartScheduler( );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif
}


/**
 * @brief	Place the task that calls G_OSAL_DelayTask() into
 * 			a Blocked state for the provided number of ticks.
 * @param	delay_ticks	Number of system ticks to delay.
 * 					If 0, the task will yield to any Ready state tasks
 * 					that share its priority.
 * 
 */
void G_OSAL_DelayTask( uint32_t delay_ticks )
{
//#if defined( FreeRTOS )
	vTaskDelay( (TickType_t)delay_ticks );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif
}


/**
 * @brief	Put the provided taskHandle from Suspended to Ready state.
 * @param	handle		Pointer to G_OSAL_TaskHandle (should be previously Suspended)
 * 
 */
void G_OSAL_ResumeTask( G_OSAL_TaskHandle handle )
{
//#if defined( FreeRTOS )
	vTaskResume( (TaskHandle_t)handle );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif
}


/**
 * @brief	Place the provided taskHandle into Suspended state.
 * @param	handle		Pointer to G_OSAL_TaskHandle (should be previously Suspended)
 *
 */
void G_OSAL_SuspendTask( G_OSAL_TaskHandle handle )
{
//#if defined( FreeRTOS )
	vTaskSuspend( (TaskHandle_t)handle );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif
}


/**
 * @brief	Yield the calling task to another task of equal priority
 * 
 */
void G_OSAL_YieldTask( void )
{
//#if defined( FreeRTOS )
	vTaskYIELD( );
//#elsif defined( POSIX )
//#elsif defined( Zephyr )
//#endif
}