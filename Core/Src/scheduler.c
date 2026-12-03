#include "scheduler.h"

#if defined(__arm__) || defined(USE_HAL_DRIVER)
#include "stm32f1xx.h"
static inline uint32_t sch_enter_critical(void) {
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}
static inline void sch_exit_critical(uint32_t primask) {
    if (!primask) {
        __enable_irq();
    }
}
#else
static inline uint32_t sch_enter_critical(void) {
    return 0U;
}
static inline void sch_exit_critical(uint32_t primask) {
    (void)primask;
}
#endif

static sTask    SCH_tasks_G[SCH_MAX_TASKS];
static uint8_t  SCH_count = 0;
static uint32_t next_task_id = 1;
static uint32_t running_task_id = NO_TASK_ID;
static uint8_t  running_task_deleted = 0;

static uint32_t get_new_task_id(void) {
    uint32_t id = next_task_id++;
    if (next_task_id == NO_TASK_ID) {
        next_task_id = 1;
    }
    return id;
}

static uint32_t sch_insert_internal(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD, uint32_t existing_id) {
    if (SCH_count >= SCH_MAX_TASKS || pFunction == 0) {
        return NO_TASK_ID;
    }

    uint8_t pos = 0;
    while (pos < SCH_count && DELAY >= SCH_tasks_G[pos].Delay) {
        DELAY -= SCH_tasks_G[pos].Delay;
        pos++;
    }

    /* Dich phai cac task phia sau vi tri chen */
    for (uint8_t i = SCH_count; i > pos; i--) {
        SCH_tasks_G[i] = SCH_tasks_G[i - 1];
    }

    uint32_t id = (existing_id != NO_TASK_ID) ? existing_id : get_new_task_id();
    SCH_tasks_G[pos].pTask  = pFunction;
    SCH_tasks_G[pos].Delay  = DELAY;
    SCH_tasks_G[pos].Period = PERIOD;
    SCH_tasks_G[pos].RunMe  = (pos == 0 && DELAY == 0) ? 1 : 0;
    SCH_tasks_G[pos].TaskID = id;
    SCH_count++;

    /* Cap nhat lai Delay tuong doi cho task dung ngay sau task moi chen */
    if (pos + 1 < SCH_count) {
        SCH_tasks_G[pos + 1].Delay -= DELAY;
    }

    return id;
}

void SCH_Init(void) {
    uint32_t primask = sch_enter_critical();
    SCH_count            = 0;
    next_task_id         = 1;
    running_task_id      = NO_TASK_ID;
    running_task_deleted = 0;
    for (uint8_t i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask  = 0;
        SCH_tasks_G[i].Delay  = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe  = 0;
        SCH_tasks_G[i].TaskID = NO_TASK_ID;
    }
    sch_exit_critical(primask);
}

uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD) {
    if (pFunction == 0) {
        return NO_TASK_ID;
    }
    uint32_t primask = sch_enter_critical();
    uint32_t res = sch_insert_internal(pFunction, DELAY, PERIOD, NO_TASK_ID);
    sch_exit_critical(primask);
    return res;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID == NO_TASK_ID) {
        return 0;
    }

    uint32_t primask = sch_enter_critical();
    if (taskID == running_task_id) {
        running_task_deleted = 1;
        sch_exit_critical(primask);
        return 1;
    }

    if (SCH_count == 0) {
        sch_exit_critical(primask);
        return 0;
    }

    uint8_t idx = SCH_MAX_TASKS;
    for (uint8_t i = 0; i < SCH_count; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {
            idx = i;
            break;
        }
    }
    if (idx == SCH_MAX_TASKS) {
        sch_exit_critical(primask);
        return 0;
    }

    uint8_t was_head_due = (idx == 0 && SCH_tasks_G[0].RunMe > 0) ? 1 : 0;

    /* Cong don Delay cua task bi xoa cho task ke tiep de giu nguyen moc thoi gian */
    if (idx + 1 < SCH_count) {
        SCH_tasks_G[idx + 1].Delay += SCH_tasks_G[idx].Delay;
    }

    for (uint8_t i = idx; i < SCH_count - 1; i++) {
        SCH_tasks_G[i] = SCH_tasks_G[i + 1];
    }

    SCH_count--;
    SCH_tasks_G[SCH_count].pTask  = 0;
    SCH_tasks_G[SCH_count].Delay  = 0;
    SCH_tasks_G[SCH_count].Period = 0;
    SCH_tasks_G[SCH_count].RunMe  = 0;
    SCH_tasks_G[SCH_count].TaskID = NO_TASK_ID;

    if (was_head_due && SCH_count > 0 && SCH_tasks_G[0].Delay == 0) {
        SCH_tasks_G[0].RunMe = 1;
    }

    sch_exit_critical(primask);
    return 1;
}

/* Ham chay trong ngat Timer 10ms - Do phuc tap O(1) */
void SCH_Update(void) {
    if (SCH_count == 0) {
        return;
    }

    if (SCH_tasks_G[0].Delay > 0) {
        SCH_tasks_G[0].Delay--;
    }
    if (SCH_tasks_G[0].Delay == 0) {
        SCH_tasks_G[0].RunMe = 1;
    }
}

/* Ham chay trong while(1) cua main.c */
void SCH_Dispatch_Tasks(void) {
    while (1) {
        uint32_t primask = sch_enter_critical();
        if (SCH_count == 0 || SCH_tasks_G[0].RunMe == 0) {
            sch_exit_critical(primask);
            break;
        }

        sTask current = SCH_tasks_G[0];

        /* Lay task dau khoi danh sach */
        for (uint8_t i = 0; i < SCH_count - 1; i++) {
            SCH_tasks_G[i] = SCH_tasks_G[i + 1];
        }
        SCH_count--;
        SCH_tasks_G[SCH_count].pTask  = 0;
        SCH_tasks_G[SCH_count].Delay  = 0;
        SCH_tasks_G[SCH_count].Period = 0;
        SCH_tasks_G[SCH_count].RunMe  = 0;
        SCH_tasks_G[SCH_count].TaskID = NO_TASK_ID;

        /* Neu task ke tiep co cung thoi diem chay (Delay == 0), kich hoat ngay */
        if (SCH_count > 0 && SCH_tasks_G[0].Delay == 0) {
            SCH_tasks_G[0].RunMe = 1;
        }

        running_task_id      = current.TaskID;
        running_task_deleted = 0;
        sch_exit_critical(primask);

        /* Thuc thi task o ngoai vung cam ngat */
        if (current.pTask != 0) {
            (*current.pTask)();
        }

        /* Neu la task dinh ky (Period > 0) va khong bi xoa khi dang chay thi chen lai */
        primask = sch_enter_critical();
        if (current.Period > 0 && !running_task_deleted && current.pTask != 0) {
            sch_insert_internal(current.pTask, current.Period, current.Period, current.TaskID);
        }
        running_task_id      = NO_TASK_ID;
        running_task_deleted = 0;
        sch_exit_critical(primask);
    }
}
