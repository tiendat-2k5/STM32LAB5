/*
 * scheduler.h
 *
 *  Created on: Oct 26, 2025
 *      Author: lenovo
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdlib.h>
#include "main.h"
extern void writeMessage(char * str);

#define SCH_MAX_TASKS 40
#define NO_TASK_ID 0

extern uint32_t timestamp;

typedef struct sTask_s{
	void (*pTask)(void);

	uint32_t Delay;

	uint32_t Period;

	uint32_t RunMe;

	uint32_t TaskID;

	struct sTask_s* pNext;
} sTask;

typedef uint32_t tByte;

#define	NO_ERROR 0
#define ERROR_SCH_TOO_MANY_TASKS 1
#define ERROR_SCH_CANNOT_DELETE_TASK 2


void SCH_Init(void);

void SCH_Update(void);

unsigned char SCH_Add_Task(void(*pFunction)(), unsigned int DELAY, unsigned int PERIOD);

void SCH_Dispatch_Tasks(void);

unsigned char SCH_Delete_Task(const tByte TASK_INDEX);

void SCH_Report_Status(void);

void SCH_Go_To_Sleep(void);

#ifdef WATCHDOG
void watchDogRefresh();
unsigned char isWatchDogReset();
void watchdogCounting();
void resetWatchdogCounting();
#endif

#endif /* INC_SCHEDULER_H_ */
