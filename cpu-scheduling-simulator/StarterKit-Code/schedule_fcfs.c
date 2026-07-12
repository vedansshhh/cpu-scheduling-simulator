/**
 * FCFS (First-Come, First-Served) Scheduling Algorithm
 * Tasks are scheduled in the order they appear in the input file.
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

// Helper function to reverse the linked list
// This is needed because insert() prepends to head, reversing input order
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

// Invoke the FCFS scheduler
void schedule() {
    // Reverse the list to get tasks in input order
    head = reverse_list(head);
    
    struct node *current = head;
    int current_time = 0;
    int total_waiting_time = 0;
    int total_turnaround_time = 0;
    int total_response_time = 0;
    int task_count = 0;
    
    // Process each task in order
    while (current != NULL) {
        Task *task = current->task;
        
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
        
        current = current->next;
    }
    
    // Calculate and print averages
    printf("\nAverage waiting time = %.2f\n", (float)total_waiting_time / task_count);
    printf("Average turnaround time = %.2f\n", (float)total_turnaround_time / task_count);
    printf("Average response time = %.2f\n", (float)total_response_time / task_count);
}