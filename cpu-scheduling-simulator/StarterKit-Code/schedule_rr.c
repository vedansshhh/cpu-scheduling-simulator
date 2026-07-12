/**
 * Round-Robin (RR) Scheduling Algorithm
 * Tasks are scheduled in a cyclic order with a fixed time quantum (10ms).
 * Each task runs for either the quantum or its remaining burst time, whichever is smaller.
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "task.h"
#include "list.h"
#include "cpu.h"
#include "schedulers.h"

// Structure to track task statistics
typedef struct {
    int tid;
    int original_burst;
    int first_run_time;
    int completion_time;
} TaskStats;

// Head of the task list
struct node *head = NULL;

// Task counter for assigning unique task IDs
int task_id = 1;

// Array to store task statistics
TaskStats *stats = NULL;
int stats_count = 0;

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

// Helper function to reverse the linked list
struct node* reverse_list(struct node *head) {
    struct node *prev = NULL;
    struct node *current = head;
    struct node *next = NULL;
    
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    
    return prev;
}

// Helper function to count nodes in the list
int count_tasks(struct node *head) {
    int count = 0;
    struct node *current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

// Invoke the Round-Robin scheduler
void schedule() {
    // Reverse the list to get tasks in input order
    head = reverse_list(head);
    
    int current_time = 0;
    int task_count = count_tasks(head);
    
    // Allocate statistics array
    stats = malloc(sizeof(TaskStats) * task_count);
    stats_count = 0;
    
    // Initialize statistics for all tasks
    struct node *temp = head;
    while (temp != NULL) {
        stats[stats_count].tid = temp->task->tid;
        stats[stats_count].original_burst = temp->task->burst;
        stats[stats_count].first_run_time = -1;
        stats[stats_count].completion_time = -1;
        stats_count++;
        temp = temp->next;
    }
    
    // Process tasks in round-robin fashion
    while (head != NULL) {
        struct node *current = head;
        struct node *prev = NULL;
        
        while (current != NULL) {
            Task *task = current->task;
            
            // Record first run time for this task
            for (int i = 0; i < stats_count; i++) {
                if (stats[i].tid == task->tid && stats[i].first_run_time == -1) {
                    stats[i].first_run_time = current_time;
                    break;
                }
            }
            
            // Determine time slice: either QUANTUM or remaining burst, whichever is smaller
            int time_slice = (task->burst <= QUANTUM) ? task->burst : QUANTUM;
            
            // Run the task for the time slice
            run(task, time_slice);
            
            // Update current time
            current_time += time_slice;
            
            // Reduce the task's remaining burst time
            task->burst -= time_slice;
            
            // If task is complete, record completion time and remove it
            if (task->burst == 0) {
                for (int i = 0; i < stats_count; i++) {
                    if (stats[i].tid == task->tid) {
                        stats[i].completion_time = current_time;
                        break;
                    }
                }
                
                // Remove this node from the list
                struct node *to_delete = current;
                if (prev == NULL) {
                    head = current->next;
                    current = head;
                } else {
                    prev->next = current->next;
                    current = current->next;
                }
                // Don't advance prev since we deleted current
                continue;
            }
            
            prev = current;
            current = current->next;
        }
    }
    
    // Calculate and print statistics
    int total_waiting_time = 0;
    int total_turnaround_time = 0;
    int total_response_time = 0;
    
    for (int i = 0; i < stats_count; i++) {
        int turnaround_time = stats[i].completion_time;  // completion - arrival (0)
        int waiting_time = turnaround_time - stats[i].original_burst;
        int response_time = stats[i].first_run_time;  // first_run - arrival (0)
        
        total_turnaround_time += turnaround_time;
        total_waiting_time += waiting_time;
        total_response_time += response_time;
    }
    
    printf("\nAverage waiting time = %.2f\n", (float)total_waiting_time / stats_count);
    printf("Average turnaround time = %.2f\n", (float)total_turnaround_time / stats_count);
    printf("Average response time = %.2f\n", (float)total_response_time / stats_count);
    
    free(stats);
}