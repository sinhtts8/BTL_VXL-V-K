#include "scheduler.h"

static sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint8_t SCH_count = 0;
static uint32_t next_task_id = 1;

static uint32_t get_new_task_id(void) {
    uint32_t id = next_task_id++;
    if (next_task_id == NO_TASK_ID) next_task_id = 1;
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

    // Dịch phải các task phía sau vị trí chèn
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

    // Cập nhật lại Delay tương đối cho task đứng ngay sau task mới chèn
    if (pos + 1 < SCH_count) {
        SCH_tasks_G[pos + 1].Delay -= DELAY;
    }

    return id;
}

void SCH_Init(void) {
    SCH_count = 0;
    next_task_id = 1;
    for (uint8_t i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask  = 0;
        SCH_tasks_G[i].Delay  = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe  = 0;
        SCH_tasks_G[i].TaskID = NO_TASK_ID;
    }
}

uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD) {
    return sch_insert_internal(pFunction, DELAY, PERIOD, NO_TASK_ID);
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID == NO_TASK_ID || SCH_count == 0) return 0;

    uint8_t idx = SCH_MAX_TASKS;
    for (uint8_t i = 0; i < SCH_count; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {
            idx = i;
            break;
        }
    }
    if (idx == SCH_MAX_TASKS) return 0;

    // Cộng dồn Delay của task bị xóa cho task kế tiếp để giữ nguyên mốc thời gian
    if (idx + 1 < SCH_count) {
        SCH_tasks_G[idx + 1].Delay += SCH_tasks_G[idx].Delay;
    }

    for (uint8_t i = idx; i < SCH_count - 1; i++) {
        SCH_tasks_G[i] = SCH_tasks_G[i + 1];
    }

    SCH_count--;
    SCH_tasks_G[SCH_count].pTask  = 0;
    SCH_tasks_G[SCH_count].TaskID = NO_TASK_ID;

    if (idx == 0 && SCH_count > 0 && SCH_tasks_G[0].Delay == 0) {
        SCH_tasks_G[0].RunMe = 1;
    }
    return 1;
}

// Hàm chạy trong ngắt Timer 10ms - Độ phức tạp O(1)
void SCH_Update(void) {
    if (SCH_count == 0) return;

    if (SCH_tasks_G[0].Delay > 0) {
        SCH_tasks_G[0].Delay--;
    }
    if (SCH_tasks_G[0].Delay == 0) {
        SCH_tasks_G[0].RunMe = 1;
    }
}

// Hàm chạy trong while(1) của main.c
void SCH_Dispatch_Tasks(void) {
    if (SCH_count > 0 && SCH_tasks_G[0].RunMe > 0) {
        sTask current = SCH_tasks_G[0];

        // Lấy task đầu khỏi danh sách
        for (uint8_t i = 0; i < SCH_count - 1; i++) {
            SCH_tasks_G[i] = SCH_tasks_G[i + 1];
        }
        SCH_count--;
        SCH_tasks_G[SCH_count].pTask  = 0;
        SCH_tasks_G[SCH_count].TaskID = NO_TASK_ID;

        // Nếu task kế tiếp có cùng thời điểm chạy (Delay == 0), kích hoạt ngay
        if (SCH_count > 0 && SCH_tasks_G[0].Delay == 0) {
            SCH_tasks_G[0].RunMe = 1;
        }

        // Thực thi task
        (*current.pTask)();

        // Nếu là task định kỳ (Period > 0) thì chèn lại; nếu Period == 0 (one-shot) thì bỏ qua
        if (current.Period > 0) {
            sch_insert_internal(current.pTask, current.Period, current.Period, current.TaskID);
        }
    }
}
