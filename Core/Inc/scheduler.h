#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>

#define SCH_MAX_TASKS   16
#define NO_TASK_ID      0

typedef struct {
    void (*pTask)(void);    // Con trỏ hàm task
    uint32_t Delay;         // Số tick (10ms) còn lại tương đối so với task trước
    uint32_t Period;        // Chu kỳ lặp lại (0 = one-shot task)
    uint8_t RunMe;          // Cờ báo sẵn sàng chạy
    uint32_t TaskID;        // ID định danh duy nhất của task
} sTask;

void SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t SCH_Delete_Task(uint32_t taskID);
void SCH_Update(void);
void SCH_Dispatch_Tasks(void);

#endif /* INC_SCHEDULER_H_ */
