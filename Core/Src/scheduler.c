/*
 * scheduler.c
 *
 *  Created on: Nov 2, 2026
 *      Author: GIGABYTE
 */

#include "scheduler.h"
#include "main.h"

static sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t SCH_count = 0;
static uint32_t current_id = 1;

static uint32_t insert_task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD, uint32_t id) {
	if (SCH_count >= SCH_MAX_TASKS || pFunc == 0) {
		return NO_TASK_ID;
	}

	uint32_t i = 0;
	uint32_t delay = DELAY;

	while (i < SCH_count && delay >= SCH_tasks_G[i].Delay) {
		delay -= SCH_tasks_G[i].Delay;
		i++;
	}

	for (uint32_t j = SCH_count; j > i; j--) {
		SCH_tasks_G[j] = SCH_tasks_G[j - 1];
	}

	if (i < SCH_count) {
		SCH_tasks_G[i + 1].Delay -= delay;
	}

	SCH_tasks_G[i].pTask = pFunc;
	SCH_tasks_G[i].Delay = delay;
	SCH_tasks_G[i].Period = PERIOD;
	SCH_tasks_G[i].RunMe = (delay == 0) ? 1 : 0;
	SCH_tasks_G[i].TaskID = id;

	SCH_count++;
	return id;
}

void SCH_Init(void) {
	__disable_irq();
	SCH_count = 0;
	current_id = 1;
	for (uint32_t i = 0; i < SCH_MAX_TASKS; i++) {
		SCH_tasks_G[i].pTask = 0;
		SCH_tasks_G[i].Delay = 0;
		SCH_tasks_G[i].Period = 0;
		SCH_tasks_G[i].RunMe = 0;
		SCH_tasks_G[i].TaskID = NO_TASK_ID;
	}
	__enable_irq();
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD) {
	__disable_irq();
	uint32_t id = current_id++;
	if (current_id == NO_TASK_ID) {
		current_id = 1;
	}
	uint32_t res = insert_task(pFunc, DELAY, PERIOD, id);
	__enable_irq();
	return res;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
	if (taskID == NO_TASK_ID || SCH_count == 0) {
		return 0;
	}

	__disable_irq();
	for (uint32_t i = 0; i < SCH_count; i++) {
		if (SCH_tasks_G[i].TaskID == taskID) {
			if (i + 1 < SCH_count) {
				SCH_tasks_G[i + 1].Delay += SCH_tasks_G[i].Delay;
			}
			for (uint32_t j = i; j + 1 < SCH_count; j++) {
				SCH_tasks_G[j] = SCH_tasks_G[j + 1];
			}
			SCH_count--;
			SCH_tasks_G[SCH_count].pTask = 0;
			SCH_tasks_G[SCH_count].Delay = 0;
			SCH_tasks_G[SCH_count].Period = 0;
			SCH_tasks_G[SCH_count].RunMe = 0;
			SCH_tasks_G[SCH_count].TaskID = NO_TASK_ID;
			__enable_irq();
			return 1;
		}
	}
	__enable_irq();
	return 0;
}

void SCH_Update(void) {
	if (SCH_count == 0) return;
	if (SCH_tasks_G[0].Delay > 0) SCH_tasks_G[0].Delay--;
	if (SCH_tasks_G[0].Delay == 0) SCH_tasks_G[0].RunMe = 1;
}

void SCH_Dispatch_Tasks(void) {
	while (1) {
		sTask temp;
		uint8_t has_task = 0;

		__disable_irq();
		if (SCH_count > 0 && SCH_tasks_G[0].Delay == 0 && SCH_tasks_G[0].RunMe > 0) {
			temp = SCH_tasks_G[0];
			has_task = 1;

			for (uint32_t j = 0; j + 1 < SCH_count; j++) {
				SCH_tasks_G[j] = SCH_tasks_G[j + 1];
			}
			SCH_count--;
			SCH_tasks_G[SCH_count].pTask = 0;
			SCH_tasks_G[SCH_count].Delay = 0;
			SCH_tasks_G[SCH_count].Period = 0;
			SCH_tasks_G[SCH_count].RunMe = 0;
			SCH_tasks_G[SCH_count].TaskID = NO_TASK_ID;

			if (SCH_count > 0 && SCH_tasks_G[0].Delay == 0) {
				SCH_tasks_G[0].RunMe = 1;
			}

			if (temp.Period > 0) {
				insert_task(temp.pTask, temp.Period, temp.Period, temp.TaskID);
			}
		}
		__enable_irq();

		if (!has_task) {
			break;
		}

		if (temp.pTask != 0) {
			(*temp.pTask)();
		}
	}
}
