/**
 * Priority with Round-Robin Scheduling Algorithm
 * Tasks are scheduled based on priority (higher number = higher priority).
 * Within each priority level, round-robin scheduling is applied with quantum = 10ms.
 * When only one task is left at a level, it runs to completion.
 * Tiebreaking: Tasks with equal priority execute in input order for RR.
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "task.h"
#include "list.h"
#include "cpu.h"
#include "schedulers.h"

// Structure to hold task with scheduling info
typedef struct {
    Task *task;
    int original_burst;  // task->burst counts down as the task runs
    int first_run_time;
    int completion_time;
} TaskInfo;

// Head of the task list
struct node *head = NULL;

// Task counter for assigning unique task IDs
int task_id = 1;

// Add a task to the list
void add(char *name, int priority, int burst) {
    Task *newTask = malloc(sizeof(Task));
    newTask->name = malloc(strlen(name) + 1);
    strcpy(newTask->name, name);
    newTask->tid = task_id++;
    newTask->priority = priority;
    newTask->burst = burst;
    
    insert(&head, newTask);
}

// Invoke the Priority with Round-Robin scheduler
void schedule() {
    // Count tasks
    int task_count = 0;
    struct node *temp = head;
    while (temp != NULL) {
        task_count++;
        temp = temp->next;
    }
    
    // Create array of tasks sorted by tid (input order)
    Task **tasks = malloc(sizeof(Task*) * task_count);
    temp = head;
    int idx = 0;
    while (temp != NULL) {
        tasks[idx++] = temp->task;
        temp = temp->next;
    }
    
    // Bubble sort by tid to get input order
    for (int i = 0; i < task_count - 1; i++) {
        for (int j = 0; j < task_count - i - 1; j++) {
            if (tasks[j]->tid > tasks[j + 1]->tid) {
                Task *t = tasks[j];
                tasks[j] = tasks[j + 1];
                tasks[j + 1] = t;
            }
        }
    }
    
    // Create task info array
    TaskInfo *task_info = malloc(sizeof(TaskInfo) * task_count);
    for (int i = 0; i < task_count; i++) {
        task_info[i].task = tasks[i];
        task_info[i].original_burst = tasks[i]->burst;
        task_info[i].first_run_time = -1;
        task_info[i].completion_time = -1;
    }
    
    int current_time = 0;
    int completed = 0;
    
    // Process tasks by priority level with RR
    while (completed < task_count) {
        // Find highest priority among remaining tasks
        int highest_priority = -1;
        for (int i = 0; i < task_count; i++) {
            if (tasks[i]->burst > 0) {
                if (highest_priority == -1 || tasks[i]->priority > highest_priority) {
                    highest_priority = tasks[i]->priority;
                }
            }
        }
        
        if (highest_priority == -1) break;
        
        // Process all tasks at this priority level with round-robin
        int has_work = 1;
        while (has_work) {
            has_work = 0;
            
            for (int i = 0; i < task_count; i++) {
                // Skip if not at current priority or already done
                if (tasks[i]->priority != highest_priority || tasks[i]->burst == 0) {
                    continue;
                }
                
                // Record first run time
                if (task_info[i].first_run_time == -1) {
                    task_info[i].first_run_time = current_time;
                }
                
                // Count the unfinished tasks at this priority level
                int tasks_left = 0;
                for (int j = 0; j < task_count; j++) {
                    if (tasks[j]->priority == highest_priority && tasks[j]->burst > 0) {
                        tasks_left++;
                    }
                }
                
                // Run for one quantum, or to completion if no other task is waiting its turn
                int time_slice = (tasks_left == 1 || tasks[i]->burst <= QUANTUM) ?
                                 tasks[i]->burst : QUANTUM;
                
                // Run the task
                run(tasks[i], time_slice);
                
                // Update time and remaining burst
                current_time += time_slice;
                tasks[i]->burst -= time_slice;
                
                // Check if task completed
                if (tasks[i]->burst == 0) {
                    task_info[i].completion_time = current_time;
                    completed++;
                } else {
                    has_work = 1;  // Still have work at this priority level
                }
            }
        }
    }
    
    // Calculate and print statistics
    int total_waiting_time = 0;
    int total_turnaround_time = 0;
    int total_response_time = 0;
    
    for (int i = 0; i < task_count; i++) {
        int turnaround_time = task_info[i].completion_time;
        int waiting_time = turnaround_time - task_info[i].original_burst;
        int response_time = task_info[i].first_run_time;
        
        total_turnaround_time += turnaround_time;
        total_waiting_time += waiting_time;
        total_response_time += response_time;
    }
    
    printf("\nAverage waiting time = %.2f\n", (float)total_waiting_time / task_count);
    printf("Average turnaround time = %.2f\n", (float)total_turnaround_time / task_count);
    printf("Average response time = %.2f\n", (float)total_response_time / task_count);
    
    free(tasks);
    free(task_info);
}