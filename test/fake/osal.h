/**
 * @file        osal.h
 * @brief       Host fake standing in for nimaltd/osal, so the tests decide what it answers.
 *
 * @author      Nima Askari (NimaLTD)
 * @website     https://nimaltd.com
 * @email       nima.askari@gmail.com
 * @github      https://www.github.com/nimaltd
 *
 * @copyright   (c) 2026 Nima Askari (NimaLTD)
 *              SPDX-License-Identifier: Apache-2.0
 *              See LICENSE.md in the project root for the full license text.
 *
 * @note        This file exists only so the library can be tested on a PC. It
 *              is not part of the shipped library: a real build uses osal.h
 *              from nimaltd/osal. The names and error values match it, and the
 *              four functions are implemented by the tests, which keep count
 *              of every lock and sleep and can make any of them fail.
 */

#ifndef OSAL_H
#define OSAL_H

/*
 * ****************************************************************************************************
 * Includes
 * ****************************************************************************************************
*/

#include <stdint.h>

/*
 * ****************************************************************************************************
 * Macros
 * ****************************************************************************************************
*/

/* The same choices as osal's. */
#define OSAL_RTOS_NONE      1
#define OSAL_RTOS_CMSIS_V1  2
#define OSAL_RTOS_CMSIS_V2  3
#define OSAL_RTOS_THREADX   4

/* An RTOS unless a build says none, so the sleep between the steps of a wait
   is tested by every build but the bare ones. */
#ifndef OSAL_RTOS
#define OSAL_RTOS           OSAL_RTOS_CMSIS_V2
#endif

/*
 * ****************************************************************************************************
 * Types
 * ****************************************************************************************************
*/

/*****************************************************************************************************/
/**
 * @brief Error values returned by the mutex functions, the same as osal's.
 */
typedef enum
{
    OSAL_ERR_NONE    = 0, /**< Done.                                             */
    OSAL_ERR_INVALID = 1, /**< A NULL mutex.                                     */
    OSAL_ERR_TIMEOUT = 2, /**< Another thread kept the mutex for the whole wait. */
    OSAL_ERR_MUTEX   = 3, /**< The RTOS could not create or take the mutex.      */
    OSAL_ERR_SEM     = 5, /**< The RTOS could not create or take the semaphore.  */

} osal_err_t;

/*****************************************************************************************************/
/**
 * @brief A mutex. The tests tell one from another by its address.
 */
typedef struct
{
    uint8_t unused; /**< C wants a member. */

} osal_mutex_t;

/*****************************************************************************************************/
/**
 * @brief A semaphore, which the test file keeps the state of.
 */
typedef struct
{
    int unused;

} osal_sem_t;

/*
 * ****************************************************************************************************
 * Public function prototypes
 * ****************************************************************************************************
*/

/*****************************************************************************************************/
/**
 * @brief Let the threads of the same priority run.
 */
void osal_yield(void);

/*****************************************************************************************************/
/**
 * @brief Pause a wait: one sleep with an RTOS, nothing without one.
 */
void osal_pause(void);

/*****************************************************************************************************/
/**
 * @brief Create a mutex, unless the test says it cannot be made.
 */
osal_err_t osal_mutex_create(osal_mutex_t *mutex);

/*****************************************************************************************************/
/**
 * @brief Take a mutex, answering as the test chose.
 */
osal_err_t osal_mutex_lock(osal_mutex_t *mutex, uint32_t timeout_ms);

/*****************************************************************************************************/
/**
 * @brief Give a mutex back.
 */
void osal_mutex_unlock(osal_mutex_t *mutex);

/*****************************************************************************************************/
/**
 * @brief Create a semaphore, empty.
 */
osal_err_t osal_sem_create(osal_sem_t *sem);

/*****************************************************************************************************/
/**
 * @brief Sleep until the semaphore is given, up to timeout_ms.
 */
osal_err_t osal_sem_take(osal_sem_t *sem, uint32_t timeout_ms);

/*****************************************************************************************************/
/**
 * @brief Give a semaphore.
 */
void osal_sem_give(osal_sem_t *sem);

/*****************************************************************************************************/
/**
 * @brief Sleep, by moving the tests' clock on.
 */
void osal_delay_ms(uint32_t ms);

#endif /* OSAL_H */
