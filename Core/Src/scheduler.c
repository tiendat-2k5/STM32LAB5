/*
 * scheduler.c
 *
 *  Created on: Oct 26, 2025
 *      Author: lenovo
 */
#include "scheduler.h"
#include "main.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"

sTask SCH_tasks_G[SCH_MAX_TASKS];
static sTask* SCH_Task_List_Head_G = NULL;


unsigned char ErrorCode = 0;
unsigned char LastErrorCode = 0;
uint32_t timestamp = 0;
char str[50];


static void SCH_Insert_Task_Sorted(sTask* pTaskToInsert) {
	uint32_t totalDelay = pTaskToInsert->Delay;
	sTask* pPre = NULL;
	sTask* pCurr = SCH_Task_List_Head_G;

	while (pCurr != NULL) {
		if (totalDelay <= pCurr->Delay){
			break;
		}

		totalDelay -= pCurr->Delay;
		pPre = pCurr;
		pCurr = pCurr->pNext;
	}

	pTaskToInsert->Delay = totalDelay;
	pTaskToInsert->pNext = pCurr;

	if(pPre == NULL) {
		SCH_Task_List_Head_G = pTaskToInsert;
	} else {
		pPre->pNext = pTaskToInsert;
	}

	if(pCurr != NULL) {
		pCurr->Delay -= pTaskToInsert->Delay;
	}

}

void SCH_Init(void){
	for (uint32_t i = 0; i < SCH_MAX_TASKS; i++){
		SCH_tasks_G[i].pTask = NULL; // Just set the task pointer to NULL
		SCH_tasks_G[i].RunMe = 0;
		SCH_tasks_G[i].Delay = 0;
		SCH_tasks_G[i].Period = 0;
		SCH_tasks_G[i].TaskID = NO_TASK_ID;
		SCH_tasks_G[i].pNext = NULL;
		SCH_Task_List_Head_G = NULL;
	}
}

//void SCH_Update(void) {
//	unsigned char Index;
//	for (Index = 0; Index < SCH_MAX_TASKS; Index++) {
//		if (SCH_tasks_G[Index].pTask) {
//			if (SCH_tasks_G[Index].Delay > 0) {
//				SCH_tasks_G[Index].Delay--;
//			}
//
//			if (SCH_tasks_G[Index].Delay == 0) {
//				SCH_tasks_G[Index].RunMe += 1;
//				if (SCH_tasks_G[Index].Period) {
//					SCH_tasks_G[Index].Delay = SCH_tasks_G[Index].Period;
//				}
//			}
//		}
//	}
//}

void SCH_Update(void) {
    if (SCH_Task_List_Head_G == NULL) {
        return;
    }

    if (SCH_Task_List_Head_G->Delay != 0) {
    	SCH_Task_List_Head_G->Delay--;
    }

    while ((SCH_Task_List_Head_G != NULL) && (SCH_Task_List_Head_G->Delay == 0)) {

        sTask* pTaskToRun = SCH_Task_List_Head_G;

        pTaskToRun->RunMe += 1;

        SCH_Task_List_Head_G = pTaskToRun->pNext;
        pTaskToRun->pNext = NULL;

        if (pTaskToRun->Period > 0) {
            pTaskToRun->Delay = pTaskToRun->Period;
            SCH_Insert_Task_Sorted(pTaskToRun);
        }
    }
}

unsigned char SCH_Add_Task(void(*pFunction)(), unsigned int DELAY, unsigned int PERIOD) {
	unsigned char Index = 0;
	while ((SCH_tasks_G[Index].pTask != 0) && (Index < SCH_MAX_TASKS)) {
		Index++;
	}
	if (Index >= SCH_MAX_TASKS){
		ErrorCode = 1;
	}
	sTask* pNewTask = &SCH_tasks_G[Index];
	SCH_tasks_G[Index].pTask = pFunction;
	SCH_tasks_G[Index].Delay = DELAY;
	SCH_tasks_G[Index].Period = PERIOD;
	SCH_tasks_G[Index].RunMe = 0;
	SCH_tasks_G[Index].TaskID = Index;
	pNewTask->pNext = NULL;

	SCH_Insert_Task_Sorted(pNewTask);

	return Index;
}

void SCH_Dispatch_Tasks(void) {
	unsigned char Index;
	for (Index = 0; Index < SCH_MAX_TASKS; Index++) {
		if (SCH_tasks_G[Index].RunMe > 0) {
			(*SCH_tasks_G[Index].pTask)();
			SCH_tasks_G[Index].RunMe -= 1;
			uint32_t time_point = timestamp;
			sprintf(str, "TaskID: %ld timeout at timestamp: %ld ms\r\n", SCH_tasks_G[Index].TaskID, time_point);
			writeMessage(str);
			if (SCH_tasks_G[Index].Period == 0) {
				SCH_Delete_Task(Index);
			}
		}
	}
	SCH_Report_Status();
//	SCH_Go_To_Sleep();
}

unsigned char SCH_Delete_Task(const tByte TASK_INDEX) {
//	if (SCH_tasks_G[TASK_INDEX].pTask == 0) {
//		ErrorCode = 2;
//	} else {
//		ErrorCode = 0;
//	}
	if (TASK_INDEX >= SCH_MAX_TASKS) {
	    ErrorCode = ERROR_SCH_CANNOT_DELETE_TASK;
	    return ErrorCode;
	}
	sTask* pTaskToDel = &SCH_tasks_G[TASK_INDEX];

	if (pTaskToDel->pTask == NULL) {
		ErrorCode = ERROR_SCH_CANNOT_DELETE_TASK;
	    return ErrorCode;
	}

	sTask* pPre = NULL;
	sTask* pCurr = SCH_Task_List_Head_G;
	uint32_t removedDelay = 0;

	while (pCurr != NULL && pCurr != pTaskToDel) {
		pPre = pCurr;
		pCurr = pCurr->pNext;
	}

	if (pCurr != NULL) {
	    removedDelay = pCurr->Delay;

	        // Gỡ nó ra khỏi danh sách
	    if (pPre == NULL) {
	            // Task ở đầu danh sách
	    	SCH_Task_List_Head_G = pCurr->pNext;
	        } else {
	            pPre->pNext = pCurr->pNext;
	        }

	        // Rất quan trọng: "Trả lại" delay của task bị xóa
	        // cho task đứng ngay sau nó (nếu có)
	        if (pCurr->pNext != NULL) {
	            pCurr->pNext->Delay += removedDelay;
	     }
	}

	SCH_tasks_G[TASK_INDEX].pTask = NULL;
	SCH_tasks_G[TASK_INDEX].Delay = 0;
	SCH_tasks_G[TASK_INDEX].Period = 0;
	SCH_tasks_G[TASK_INDEX].RunMe = 0;
	SCH_tasks_G[TASK_INDEX].TaskID = NO_TASK_ID;
	SCH_tasks_G[TASK_INDEX].pNext = NULL;

	ErrorCode = NO_ERROR;
	return ErrorCode;
}

int ErrorTickCount = 0;
void SCH_Report_Status(void) {
#ifdef SCH_REPORT_ERRORS
	if (ErrorCode != LastErrorCode) {
		TaskID_ScreenControl = schedulerAddTask(updateLEDMatrix, 10, 1, NULLPTR);
		setMatrixErrorCode(ErrorCode);
		LastErrorCode = ErrorCode;
		if (ErrorCode_G != 0) {
			ErrorTickCount = 60000;
		} else {
			ErrorTickCount = 0;
		}
	} else {
		if (ErrorTickCount != 0) {
			if (--ErrorTickCount == 0) {
				ErrorCode = 0;
			}
		}
	}
#endif
}

void SCH_Go_To_Sleep(void) {

}


#ifdef WATCHDOG
//watchdog section
IWDG_HandleTypeDef hiwdg ;
static uint32_t counterForWatchdog = 0;
void MX_IWDG_Init(){
	hiwdg.Instance = IWDG;
	hiwdg.Init.Prescaler = IWDG_PRESCALER_32;
	hiwdg.Readload = 4095;
	if(HAL_IWDG_Init(&hiwdg) != HAL_OK) Error_Handler();
}

void watchDogRefresh(){
	HAL_IWDG_Refresh(&hiwdg);
}
unsigned char isWatchDogReset(){
	if(counterForWatchdog > 3) return 1;
	else return 0;
}
void watchdogCounting(){
	counterForWatchdog++;
}
void resetWatchdogCounting(){
	counterForWatchdog = 0;
}
#endif
