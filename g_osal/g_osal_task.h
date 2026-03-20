/**
 * ===================================================================
 *  File Name: g_osal_task.h
 *  Type     : C header file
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


 #ifndef __G_OSAL_TASK_H__
#define __G_OSAL_TASK_H__



/**
 * ===================================================================
 * @brief	Type definitions
 * ===================================================================
 */

/** Type forward-declaration for agnostic task function */
typedef void ( * G_OSAL_Task )( void * param );


/** Type forward-declaration for opaque task handle */
typedef void * G_OSAL_TaskHandle;


/** Structure for task attributes */
typedef struct
{
	const char * taskName;		/// Task descriptor string for debugging
	uint32_t stackSize;			/// Size of stack to reserve for the task
	uint32_t priority;			/// Task priority
	void * param;				/// Task function's arguments
} G_OSAL_TaskAttributes;



/**
 * ===================================================================
 * @brief	Function declarations
 * ===================================================================
 */

/**
 * @brief	Creates a task.
 * 			Example: G_OSAL_CreateTask( TaskX, &TaskX_handle, &TaskX_attr );
 * @param	function	G_OSAL_Task pointer to the task function
 * @param	handle		Pointer to G_OSAL_TaskHandle
 * @param	attributes	Constant G_OSAL_TaskAttributes containing the function's attributes
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_OSAL_CreateTask( G_OSAL_Task function, G_OSAL_TaskHandle * handle, const G_OSAL_TaskAttributes * attributes );


/**
 * @brief	Deletes a task handled by G_OSAL_TaskHandle.
 * @param	handle		Pointer to G_OSAL_TaskHandle
 * 
 */
void G_OSAL_DeleteTask( G_OSAL_TaskHandle handle );


/**
 * @brief	Start the RTOS scheduler.
 *
 */
void G_OSAL_StartScheduler( void );


/**
 * @brief	Place the task that calls G_OSAL_DelayTask() into
 * 			a Blocked state for the provided number of ticks.
 * @param	delay_ticks	Number of system ticks to delay.
 * 				If 0, the task will yield to any Ready state tasks
 * 				that share its priority.
 * 
 */
void G_OSAL_DelayTask( uint32_t delay_ticks );


/**
 * @brief	Put the provided taskHandle from Suspended to Ready state.
 * @param	handle		Pointer to G_OSAL_TaskHandle (should be previously Suspended)
 * 
 */
void G_OSAL_ResumeTask( G_OSAL_TaskHandle handle );


/**
 * @brief	Place the provided taskHandle into Suspended state.
 * @param	handle		Pointer to G_OSAL_TaskHandle (should be previously Suspended)
 *
 */
void G_OSAL_SuspendTask( G_OSAL_TaskHandle handle );


/**
 * @brief	Yield the calling task to another task of equal priority
 * 
 */
void G_OSAL_YieldTask( void );




#endif /*__G_OSAL_TASK_H__*/