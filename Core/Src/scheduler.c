/*
 * scheduler.c
 *
 *  Created on: Nov 29, 2026
 *      Author: huyle
 */


#include "scheduler.h"

sTask   SCH_tasks_G[SCH_MAX_TASKS];
uint8_t Error_code_G = 0;

static volatile uint8_t  sch_head = SCH_NULL;  /* delta queue*/
static uint8_t           sch_free = SCH_NULL;  /* free list */
static volatile uint32_t sch_lag  = 0;      // Tick drift
static uint32_t          sch_next_id = 0;   // create next ID
static uint8_t           sch_inited  = 0;

// critical section
static inline uint32_t sch_enter(void) {
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}
static inline void sch_exit(uint32_t primask) {
    if (primask == 0) __enable_irq();
}


static void sch_init_locked(void) {
    for (uint8_t i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask  = NULL;
        SCH_tasks_G[i].Delay  = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe  = 0;
        SCH_tasks_G[i].TaskID = NO_TASK_ID;
        SCH_tasks_G[i].next   = (i + 1 < SCH_MAX_TASKS) ? (uint8_t)(i + 1) : SCH_NULL;
    }
    sch_free   = 0;
    sch_head   = SCH_NULL;
    sch_lag    = 0;
    sch_inited = 1;
}

static void sch_release_slot(uint8_t idx) {
    SCH_tasks_G[idx].pTask  = NULL;
    SCH_tasks_G[idx].Delay  = 0;
    SCH_tasks_G[idx].Period = 0;
    SCH_tasks_G[idx].RunMe  = 0;
    SCH_tasks_G[idx].TaskID = NO_TASK_ID;
    SCH_tasks_G[idx].next   = sch_free;
    sch_free = idx;
}

static void sch_insert_node(uint8_t idx, uint32_t rel) {
    uint8_t prev = SCH_NULL;
    uint8_t cur  = sch_head;

    while (cur != SCH_NULL && rel >= SCH_tasks_G[cur].Delay) {
        rel -= SCH_tasks_G[cur].Delay;
        prev = cur;
        cur  = SCH_tasks_G[cur].next;
    }
    SCH_tasks_G[idx].Delay = rel;
    SCH_tasks_G[idx].RunMe = 0;
    SCH_tasks_G[idx].next  = cur;
    if (cur != SCH_NULL) {
        SCH_tasks_G[cur].Delay -= rel;
    }
    if (prev == SCH_NULL) sch_head = idx;
    else   SCH_tasks_G[prev].next = idx;
}

// Tick drift
static void sch_apply_lag(void) {
    while (sch_lag > 0 && sch_head != SCH_NULL) {
        uint8_t h = sch_head;
        if (SCH_tasks_G[h].Delay >= sch_lag) {
            SCH_tasks_G[h].Delay -= sch_lag;
            sch_lag = 0;
        } else {
            sch_lag -= SCH_tasks_G[h].Delay;
            SCH_tasks_G[h].Delay = 0;
            break;
        }
    }
    if (sch_head == SCH_NULL) sch_lag = 0;
}


static void sch_arm_head(void) {
    uint8_t h = sch_head;
    if (h != SCH_NULL && SCH_tasks_G[h].Delay == 0 && SCH_tasks_G[h].RunMe == 0) {
        SCH_tasks_G[h].RunMe = 1;
    }
}

void SCH_Init(void) {
    uint32_t p = sch_enter();
    sch_init_locked();
    Error_code_G = 0;
    sch_exit(p);
}

void SCH_Update(void) {
    uint8_t h = sch_head;
    if (h == SCH_NULL) return;

    if (SCH_tasks_G[h].Delay > 0) {
        if (--SCH_tasks_G[h].Delay == 0) {
            SCH_tasks_G[h].RunMe++;
        }
    } else {
        sch_lag++;
    }
}

uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD) {
    if (pFunction == NULL) return NO_TASK_ID;

    uint32_t p = sch_enter();
    if (!sch_inited) sch_init_locked();

    if (sch_free == SCH_NULL) {
        Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
        sch_exit(p);
        return NO_TASK_ID;
    }

    uint8_t idx = sch_free;
    sch_free = SCH_tasks_G[idx].next;

    if (++sch_next_id == NO_TASK_ID) sch_next_id = 1;

    uint32_t delay_tick  = (DELAY  + SCH_TICK_MS - 1) / SCH_TICK_MS;
    uint32_t period_tick = (PERIOD + SCH_TICK_MS - 1) / SCH_TICK_MS;
    SCH_tasks_G[idx].pTask  = pFunction;
    SCH_tasks_G[idx].Period = period_tick;
    SCH_tasks_G[idx].TaskID = sch_next_id;

    sch_insert_node(idx, delay_tick + sch_lag);
    sch_arm_head();

    uint32_t id = SCH_tasks_G[idx].TaskID;
    sch_exit(p);
    return id;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID == NO_TASK_ID) {
        Error_code_G = ERROR_SCH_CANNOT_DELETE_TASK;
        return RETURN_ERROR;
    }

    uint32_t p = sch_enter();
    uint8_t prev = SCH_NULL;
    uint8_t cur  = sch_head;

    while (cur != SCH_NULL && SCH_tasks_G[cur].TaskID != taskID) {
        prev = cur;
        cur  = SCH_tasks_G[cur].next;
    }

    if (cur == SCH_NULL) {
        Error_code_G = ERROR_SCH_CANNOT_DELETE_TASK;
        sch_exit(p);
        return RETURN_ERROR;
    }

    uint8_t nxt = SCH_tasks_G[cur].next;
    if (nxt != SCH_NULL) {
        SCH_tasks_G[nxt].Delay += SCH_tasks_G[cur].Delay;
    }
    if (prev == SCH_NULL) {
        sch_head = nxt;
        sch_apply_lag();
        sch_arm_head();
    } else {
        SCH_tasks_G[prev].next = nxt;
    }
    sch_release_slot(cur);

    sch_exit(p);
    return RETURN_NORMAL;
}

void SCH_Dispatch_Tasks(void) {
   while(1) {
        uint32_t p = sch_enter();
        uint8_t idx = sch_head;

        if (idx == SCH_NULL || SCH_tasks_G[idx].RunMe == 0) {
            sch_exit(p);
            break;
        }

        void (*pTask)(void) = SCH_tasks_G[idx].pTask;
        SCH_tasks_G[idx].RunMe--;
        sch_head = SCH_tasks_G[idx].next;

        if (SCH_tasks_G[idx].Period > 0) {
            sch_insert_node(idx, SCH_tasks_G[idx].Period);
        } else {
            sch_release_slot(idx);
        }
        sch_apply_lag();
        sch_arm_head();
        sch_exit(p);

        if (pTask != NULL) (*pTask)();
    }
}
