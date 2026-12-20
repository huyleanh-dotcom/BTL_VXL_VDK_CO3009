/*
 * scheduler.h
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_


#include "global.h"

#define SCH_MAX_TASKS        40    	// Number of Tasks
#define SCH_TICK_MS          10     // Tick

#ifndef SCH_ENABLE_SLEEP
#define SCH_ENABLE_SLEEP     0
#endif


#define NO_TASK_ID           0
#define SCH_NULL             0xFF

#ifndef RETURN_NORMAL
#define RETURN_NORMAL        0
#endif
#ifndef RETURN_ERROR
#define RETURN_ERROR         1
#endif

#define ERROR_SCH_TOO_MANY_TASKS      1
#define ERROR_SCH_CANNOT_DELETE_TASK  2

typedef struct {
    void     (*pTask)(void);
    uint32_t Delay;
    uint32_t Period;
    uint8_t  RunMe;
    uint32_t TaskID;
    uint8_t  next;
} sTask;

extern sTask   SCH_tasks_G[SCH_MAX_TASKS];
extern uint8_t Error_code_G;

void     SCH_Init(void);

void     SCH_Update(void);
void     SCH_Dispatch_Tasks(void);

uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t  SCH_Delete_Task(uint32_t taskID);


#endif /* INC_SCHEDULER_H_ */
