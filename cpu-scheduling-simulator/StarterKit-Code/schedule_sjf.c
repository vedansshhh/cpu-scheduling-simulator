/**
 * SJF (Shortest Job First) Scheduling Algorithm
 * Tasks are scheduled in order of shortest CPU burst.
 * Tiebreaking: Tasks with equal burst times execute in input order.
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

// Helper function to find and return the task with shortest burst time
// If there's a tie, pick the one that appeared first in the input (lowest tid)
Task* pick_shortest_job(struct node **head_ref) {
    if (*head_ref == NULL) {
        return NULL;
    }
    
    struct node *current = *head_ref;
    Task *shortest_task = NULL;
    int shortest_burst = -1;
    int shortest_tid = -1;
    
    // Find the task with shortest burst (and lowest tid for ties)
    while (current != NULL) {
        Task *task = current->task;
        
        if (shortest_task == NULL || 
            task->burst < shortest_burst || 
            (task->burst == shortest_burst && task->tid < shortest_tid)) {
            shortest_burst = task->burst;
            shortest_tid = task->tid;
            shortest_task = task;
        }
        current = current->next;
    }
    
    // Remove the shortest task from the list
    if (shortest_task != NULL) {
        delete(head_ref, shortest_task);
    }
    
    return shortest_task;
}

// Invoke the SJF scheduler
void schedule() {
    int current_time = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;
    int total_response_time = 0;
    int task_count = 0;
    
    // Process tasks in order of shortest burst time
    Task *task;
    while ((task = pick_shortest_job(&head)) != NULL) {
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