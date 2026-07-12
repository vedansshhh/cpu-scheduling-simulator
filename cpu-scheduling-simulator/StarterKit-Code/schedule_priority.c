/**
 * Priority Scheduling Algorithm
 * Tasks are scheduled based on priority (higher number = higher priority).
 * Tiebreaking: Tasks with equal priority execute in input order.
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "task.h"
#include "list.h"
#include "cpu.h"
#include "schedulers.h"

// Head of the task list
struct node *head = NULL;

// Task counter for assigning unique task IDs
int task_id = 1;

// Add a task to the list
void add(char *name, int priority, int burst) {
    // Create a new task
    Task *newTask = malloc(sizeof(Task));
    newTask->name = malloc(strlen(name) + 1);
    strcpy(newTask->name, name);
    newTask->tid = task_id++;
    newTask->priority = priority;
    newTask->burst = burst;
    
    // Insert task into the list
    insert(&head, newTask);
}

// Helper function to find and return the task with highest priority
// If there's a tie, pick the one that appeared first in the input (lowest tid)
Task* pick_highest_priority(struct node **head_ref) {
    if (*head_ref == NULL) {
        return NULL;
    }
    
    struct node *current = *head_ref;
    Task *highest_priority_task = NULL;
    int highest_priority = -1;
    int lowest_tid = -1;
    
    // Find the task with highest priority (and lowest tid for ties)
    while (current != NULL) {
        Task *task = current->task;
        
        if (highest_priority_task == NULL || 
            task->priority > highest_priority || 
            (task->priority == highest_priority && task->tid < lowest_tid)) {
            highest_priority = task->priority;
            lowest_tid = task->tid;
            highest_priority_task = task;
        }
        current = current->next;
    }
    
    // Remove the highest priority task from the list
    if (highest_priority_task != NULL) {
        delete(head_ref, highest_priority_task);
    }
    
    return highest_priority_task;
}

// Invoke the Priority scheduler
void schedule() {
    int current_time = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;
    int total_response_time = 0;
    int task_count = 0;
    
    // Process tasks in order of highest priority
    Task *task;
    while ((task = pick_highest_priority(&head)) != NULL) {
        // Response time = start time - arrival time (0 for all tasks)
        int response_time = current_time;
        
        // Run the task for its full burst time
        run(task, task->burst);
        
        // Update current time
        current_time += task->burst;
        
        // Turnaround time = completion time - arrival time (0 for all tasks)
        int turnaround_time = current_time;
        
        // Waiting time = turnaround time - burst time
        int waiting_time = turnaround_time - task->burst;
        
        // Accumulate statistics
        total_response_time += response_time;
        total_turnaround_time += turnaround_time;
        total_waiting_time += waiting_time;
        task_count++;
    }
    
    // Calculate and print averages
    printf("\nAverage waiting time = %.2f\n", (float)total_waiting_time / task_count);
    printf("Average turnaround time = %.2f\n", (float)total_turnaround_time / task_count);
    printf("Average response time = %.2f\n", (float)total_response_time / task_count);
}