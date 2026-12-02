// clang-format off
//
// RISCV specific defines
#define configMTIME_BASE_ADDRESS    (0)
#define configMTIMECMP_BASE_ADDRESS (0)
#define configISR_STACK_SIZE_WORDS  (512)

#define configUSE_PREEMPTION (1)
#define configUSE_PORT_OPTIMISED_TASK_SELECTION (0)
#define configUSE_TICKLESS_IDLE (0)
#define configCPU_CLOCK_HZ (50000000)
#define configTICK_RATE_HZ (1000)
#define configMAX_PRIORITIES (7)
#define configMINIMAL_STACK_SIZE ( (unsigned short) 128)
#define configMAX_TASK_NAME_LEN  (16)
#define configUSE_16_BIT_TICKS (0)
#define configIDLE_SHOULD_YIELD (0)
#define configUSE_TASK_NOTIFICATIONS (1)
#define configTASK_NOTIFICATION_ARRAY_ENTRIES (3)
#define configUSE_MUTEXES (1)
#define configUSE_RECURSIVE_MUTEXES (1)
#define configUSE_COUNTING_SEMAPHORES (1)
#define configUSE_ALTERNATIVE_API (0)
#define configCHECK_FOR_STACK_OVERFLOW (0)
#define configQUEUE_REGISTRY_SIZE (8)
#define configUSE_QUEUE_SETS (1)
#define configUSE_TIME_SLICING (0)
#define configUSE_NEWLIB_REENTRANT (0)
#define configENABLE_BACKWARD_COMPATIBILITY (0)
#define configNUM_THREAD_LOCAL_STORAGE_POINTERS (0)

/* Hook related definitions. */
#define configUSE_IDLE_HOOK (0)
#define configUSE_MALLOC_FAILED_HOOK (1) // requires that void vApplicationMallocFailedHook( void ) is implemented
#define configUSE_DAEMON_TASK_STARTUP_HOOK (0)
#define configUSE_TICK_HOOK (0)

/* Memory allocation related definitions.  */
#define configSUPPORT_STATIC_ALLOCATION (0)
#define configSUPPORT_DYNAMIC_ALLOCATION (1)
#define configTOTAL_HEAP_SIZE (0x2000)

/* Run time and task stats gathering related definitions. */
#define configGENERATE_RUN_TIME_STATS (0)
#define configUSE_STATS_FORMATTING_FUNCTIONS (0)
#define configUSE_TRACE_FACILITY (0)

/* Co-routine definitions. */
#define configUSE_CO_ROUTINES 0
#define configUSE_CO_ROUTINE_PRIORITIES (2)

/* Software Timer definitions. */
#define configUSE_TIMERS (0)
#define configTIMER_TASK_PRIORITY ( configMAX_PRIORITIES - 1)
#define configTIMER_QUEUE_LENGTH (8)
#define configTIMER_TASK_STACK_DEPTH (160)

#define configENABLE_MPU (0)
#define configENABLE_FPU (0)

// ******************************************************************************/
/* Definitions that include or exclude functionality. *************************/
/******************************************************************************/

/* Set the following configUSE_* constants to 1 to include the named feature in
 * the build, or 0 to exclude the named feature from the build. */
#define configUSE_TASK_NOTIFICATIONS           1
#define configUSE_MUTEXES                      1
#define configUSE_RECURSIVE_MUTEXES            1
#define configUSE_COUNTING_SEMAPHORES          1
#define configUSE_QUEUE_SETS                   0
#define configUSE_APPLICATION_TASK_TAG         0

/* USE_POSIX_ERRNO enables the task global FreeRTOS_errno variable which will
 * contain the most recent error for that task. */
#define configUSE_POSIX_ERRNO                  0

/* Set the following INCLUDE_* constants to 1 to include the named API function,
 * or 0 to exclude the named API function.  Most linkers will remove unused
 * functions even when the constant is 1. */
#define INCLUDE_vTaskPrioritySet               1
#define INCLUDE_uxTaskPriorityGet              1
#define INCLUDE_vTaskDelete                    1
#define INCLUDE_vTaskSuspend                   1
#define INCLUDE_xTaskDelayUntil                1
#define INCLUDE_vTaskDelay                     1
#define INCLUDE_xTaskGetSchedulerState         1
#define INCLUDE_xTaskGetCurrentTaskHandle      1
#define INCLUDE_uxTaskGetStackHighWaterMark    0
#define INCLUDE_xTaskGetIdleTaskHandle         1
#define INCLUDE_eTaskGetState                  1
#define INCLUDE_xTimerPendFunctionCall         0
#define INCLUDE_xTaskAbortDelay                1
#define INCLUDE_xTaskGetHandle                 1
#define INCLUDE_xTaskResumeFromISR             1
// clang-format on/
