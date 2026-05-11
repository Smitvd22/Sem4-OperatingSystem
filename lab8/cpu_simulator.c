#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <limits.h>
#include <stdbool.h>

#define MAX_PROCESSES 1000
#define MAX_QUANTUM 20
#define MIN_QUANTUM 2

// Process structure
typedef struct {
    int id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int completion_time;
    int waiting_time;
    int turnaround_time;
    int response_time;
    int priority;
    int deadline;
    bool started;
} Process;

// Function prototypes
void generate_processes(Process processes[], int n);
void copy_processes(Process source[], Process dest[], int n);
void fcfs(Process processes[], int n);
void sjf(Process processes[], int n);
void srtn(Process processes[], int n);
void priority(Process processes[], int n);
void round_robin(Process processes[], int n, int quantum);
void calculate_metrics(Process processes[], int n, double *cpu_util, double *avg_waiting, double *avg_turnaround, double *avg_response);
void print_gantt_chart(Process processes[], int n);
void write_process_data(Process processes[], int n, const char* filename);
void write_results_to_file(Process processes[], int n, const char* algo_name, int quantum, FILE* output_file);
void print_results(Process processes[], int n, const char* algo_name, int quantum);
void print_comparison_table(double metrics[][4], const char* algo_names[], int algo_count);
void write_comparison_table(double metrics[][4], const char* algo_names[], int algo_count, FILE* output_file);
void write_gantt_chart(Process processes[], int n, const char* algo_name, FILE* output_file);

int main() {
    Process original_processes[MAX_PROCESSES];
    Process processes[MAX_PROCESSES];
    int n, choice;
    double metrics[6][4]; // Stores metrics for all algorithms [CPU util, avg wait, avg turnaround, avg response]
    const char* algo_names[6] = {"FCFS", "SJF", "SRTN", "Priority", "RR (Q=4)", "RR (Q=8)"};
    
    srand(time(NULL)); // Seed the random number generator
    
    printf("Hi! Welcome to CPU Scheduling Simulator. Please give me required parameters.\n");
    printf("Scheduling algorithm - (1) FCFS (2) RR (3) SJF (4) SRTN (5) Priority (6) All\n");
    
    char choice_str[10];
    scanf("%s", choice_str);
    
    if (strcmp(choice_str, "ALL") == 0 || strcmp(choice_str, "All") == 0 || strcmp(choice_str, "all") == 0) {
        choice = 6;
    } else {
        choice = atoi(choice_str);
    }
    
    printf("No. of Processes in the system: ");
    scanf("%d", &n);
    
    if (n <= 0 || n > MAX_PROCESSES) {
        printf("Invalid number of processes. Please enter a value between 1 and %d.\n", MAX_PROCESSES);
        return 1;
    }
    
    printf("Wait.... Generating Schedules...\n");
    
    // Generate random process data
    generate_processes(original_processes, n);
    
    // Write process data to file
    write_process_data(original_processes, n, "process_data.tex");
    
    // Open output file
    FILE* output_file = fopen("Output.tex", "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        return 1;
    }
    
    // In main(), update the LaTeX preamble
    fprintf(output_file, "\\documentclass[11pt]{article}\n");
    fprintf(output_file, "\\usepackage{pgfgantt}\n");
    fprintf(output_file, "\\usepackage{booktabs}\n");
    fprintf(output_file, "\\usepackage{longtable}\n");
    fprintf(output_file, "\\usepackage{xcolor}\n");
    fprintf(output_file, "\\pagestyle{empty}\n");
    fprintf(output_file, "\\begin{document}\n");
    fprintf(output_file, "\\section{CPU Scheduling Simulator Results}\n");
    fprintf(output_file, "Number of Processes: %d\n\n", n);
    
    switch (choice) {
        case 1: // FCFS
            copy_processes(original_processes, processes, n);
            fcfs(processes, n);
            calculate_metrics(processes, n, &metrics[0][0], &metrics[0][1], &metrics[0][2], &metrics[0][3]);
            print_results(processes, n, "FCFS", 0);
            write_results_to_file(processes, n, "FCFS", 0, output_file);
            write_gantt_chart(processes, n, "FCFS", output_file);
            break;
            
        case 2: // RR
            {
                int quantum;
                printf("Enter time quantum: ");
                scanf("%d", &quantum);
                
                copy_processes(original_processes, processes, n);
                round_robin(processes, n, quantum);
                calculate_metrics(processes, n, &metrics[4][0], &metrics[4][1], &metrics[4][2], &metrics[4][3]);
                print_results(processes, n, "Round Robin", quantum);
                write_results_to_file(processes, n, "Round Robin", quantum, output_file);
                write_gantt_chart(processes, n, "Round Robin", output_file);
            }
            break;
            
        case 3: // SJF
            copy_processes(original_processes, processes, n);
            sjf(processes, n);
            calculate_metrics(processes, n, &metrics[1][0], &metrics[1][1], &metrics[1][2], &metrics[1][3]);
            print_results(processes, n, "SJF", 0);
            write_results_to_file(processes, n, "SJF", 0, output_file);
            write_gantt_chart(processes, n, "SJF", output_file);
            break;
            
        case 4: // SRTN
            copy_processes(original_processes, processes, n);
            srtn(processes, n);
            calculate_metrics(processes, n, &metrics[2][0], &metrics[2][1], &metrics[2][2], &metrics[2][3]);
            print_results(processes, n, "SRTN", 0);
            write_results_to_file(processes, n, "SRTN", 0, output_file);
            write_gantt_chart(processes, n, "SRTN", output_file);
            break;
            
        case 5: // Priority
            copy_processes(original_processes, processes, n);
            priority(processes, n);
            calculate_metrics(processes, n, &metrics[3][0], &metrics[3][1], &metrics[3][2], &metrics[3][3]);
            print_results(processes, n, "Priority", 0);
            write_results_to_file(processes, n, "Priority", 0, output_file);
            write_gantt_chart(processes, n, "Priority", output_file);
            break;
            
        case 6: // All
            // FCFS
            copy_processes(original_processes, processes, n);
            fcfs(processes, n);
            calculate_metrics(processes, n, &metrics[0][0], &metrics[0][1], &metrics[0][2], &metrics[0][3]);
            print_results(processes, n, "FCFS", 0);
            write_results_to_file(processes, n, "FCFS", 0, output_file);
            write_gantt_chart(processes, n, "FCFS", output_file);
            
            // SJF
            copy_processes(original_processes, processes, n);
            sjf(processes, n);
            calculate_metrics(processes, n, &metrics[1][0], &metrics[1][1], &metrics[1][2], &metrics[1][3]);
            print_results(processes, n, "SJF", 0);
            write_results_to_file(processes, n, "SJF", 0, output_file);
            write_gantt_chart(processes, n, "SJF", output_file);
            
            // SRTN
            copy_processes(original_processes, processes, n);
            srtn(processes, n);
            calculate_metrics(processes, n, &metrics[2][0], &metrics[2][1], &metrics[2][2], &metrics[2][3]);
            print_results(processes, n, "SRTN", 0);
            write_results_to_file(processes, n, "SRTN", 0, output_file);
            write_gantt_chart(processes, n, "SRTN", output_file);
            
            // Priority
            copy_processes(original_processes, processes, n);
            priority(processes, n);
            calculate_metrics(processes, n, &metrics[3][0], &metrics[3][1], &metrics[3][2], &metrics[3][3]);
            print_results(processes, n, "Priority", 0);
            write_results_to_file(processes, n, "Priority", 0, output_file);
            write_gantt_chart(processes, n, "Priority", output_file);
            
            // RR with quantum = 4
            copy_processes(original_processes, processes, n);
            round_robin(processes, n, 4);
            calculate_metrics(processes, n, &metrics[4][0], &metrics[4][1], &metrics[4][2], &metrics[4][3]);
            print_results(processes, n, "Round Robin", 4);
            write_results_to_file(processes, n, "Round Robin", 4, output_file);
            write_gantt_chart(processes, n, "Round Robin", output_file);
            
            // RR with quantum = 8
            copy_processes(original_processes, processes, n);
            round_robin(processes, n, 8);
            calculate_metrics(processes, n, &metrics[5][0], &metrics[5][1], &metrics[5][2], &metrics[5][3]);
            print_results(processes, n, "Round Robin", 8);
            write_results_to_file(processes, n, "Round Robin", 8, output_file);
            write_gantt_chart(processes, n, "Round Robin", output_file);
            
            // Print comparison table
            print_comparison_table(metrics, algo_names, 6);
            write_comparison_table(metrics, algo_names, 6, output_file);
            break;
            
        default:
            printf("Invalid choice.\n");
            fclose(output_file);
            return 1;
    }
    
    fprintf(output_file, "\\end{document}\n");
    fclose(output_file);
    
    printf("DONE. Please check output file Output.tex for all the results.\n");
    
    return 0;
}

void generate_processes(Process processes[], int n) {
    int i;
    
    for (i = 0; i < n; i++) {
        processes[i].id = i + 1;
        processes[i].arrival_time = rand() % 100;  // Arrival time between 0-99
        processes[i].burst_time = (rand() % 30) + 1;  // Burst time between 1-30
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].priority = rand() % 10 + 1;  // Priority between 1-10
        processes[i].deadline = processes[i].arrival_time + processes[i].burst_time + (rand() % 50);  // Deadline
        processes[i].started = false;
    }
}

void copy_processes(Process source[], Process dest[], int n) {
    int i;
    
    for (i = 0; i < n; i++) {
        dest[i] = source[i];
        dest[i].remaining_time = dest[i].burst_time;
        dest[i].completion_time = 0;
        dest[i].waiting_time = 0;
        dest[i].turnaround_time = 0;
        dest[i].response_time = -1;
        dest[i].started = false;
    }
}

void fcfs(Process processes[], int n) {
    int i, current_time = 0;
    
    // Sort processes by arrival time
    for (i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (processes[j].arrival_time > processes[j + 1].arrival_time) {
                Process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
    
    // Execute processes
    for (i = 0; i < n; i++) {
        // If current time is less than arrival time, update current time
        if (current_time < processes[i].arrival_time) {
            current_time = processes[i].arrival_time;
        }
        
        // Set response time if not already set
        if (processes[i].response_time == -1) {
            processes[i].response_time = current_time - processes[i].arrival_time;
        }
        
        // Execute process
        current_time += processes[i].burst_time;
        
        // Update completion time
        processes[i].completion_time = current_time;
        
        // Calculate turnaround time and waiting time
        processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;
        processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
    }
}

void sjf(Process processes[], int n) {
    int i, j, current_time = 0, completed = 0;
    int* is_completed = (int*)calloc(n, sizeof(int));
    
    // Set all arrival times to 0 for SJF (as required)
    for (i = 0; i < n; i++) {
        processes[i].arrival_time = 0;
    }
    
    while (completed != n) {
        int shortest_job = -1;
        int min_burst = INT_MAX;
        
        for (i = 0; i < n; i++) {
            if (is_completed[i] == 0 && processes[i].arrival_time <= current_time && processes[i].burst_time < min_burst) {
                min_burst = processes[i].burst_time;
                shortest_job = i;
            }
        }
        
        if (shortest_job == -1) {
            current_time++;
            continue;
        }
        
        // Set response time if not already set
        if (processes[shortest_job].response_time == -1) {
            processes[shortest_job].response_time = current_time - processes[shortest_job].arrival_time;
        }
        
        // Execute the shortest job
        current_time += processes[shortest_job].burst_time;
        
        // Update completion time
        processes[shortest_job].completion_time = current_time;
        
        // Calculate turnaround time and waiting time
        processes[shortest_job].turnaround_time = processes[shortest_job].completion_time - processes[shortest_job].arrival_time;
        processes[shortest_job].waiting_time = processes[shortest_job].turnaround_time - processes[shortest_job].burst_time;
        
        is_completed[shortest_job] = 1;
        completed++;
    }
    
    free(is_completed);
}

void srtn(Process processes[], int n) {
    int current_time = 0, completed = 0;
    int* is_completed = (int*)calloc(n, sizeof(int));
    
    while (completed != n) {
        int shortest_job = -1;
        int min_remaining = INT_MAX;
        
        for (int i = 0; i < n; i++) {
            if (is_completed[i] == 0 && processes[i].arrival_time <= current_time && processes[i].remaining_time < min_remaining) {
                min_remaining = processes[i].remaining_time;
                shortest_job = i;
            }
        }
        
        if (shortest_job == -1) {
            current_time++;
            continue;
        }
        
        // Set response time if this is the first time this process is running
        if (!processes[shortest_job].started) {
            processes[shortest_job].response_time = current_time - processes[shortest_job].arrival_time;
            processes[shortest_job].started = true;
        }
        
        // Reduce remaining time of the process
        processes[shortest_job].remaining_time--;
        current_time++;
        
        // If process is completed
        if (processes[shortest_job].remaining_time == 0) {
            // Update completion time
            processes[shortest_job].completion_time = current_time;
            
            // Calculate turnaround time and waiting time
            processes[shortest_job].turnaround_time = processes[shortest_job].completion_time - processes[shortest_job].arrival_time;
            processes[shortest_job].waiting_time = processes[shortest_job].turnaround_time - processes[shortest_job].burst_time;
            
            is_completed[shortest_job] = 1;
            completed++;
        }
    }
    
    free(is_completed);
}

void priority(Process processes[], int n) {
    int current_time = 0, completed = 0;
    int* is_completed = (int*)calloc(n, sizeof(int));
    
    while (completed != n) {
        int highest_priority = -1;
        int max_priority = INT_MAX;  // Lower value means higher priority
        
        for (int i = 0; i < n; i++) {
            if (is_completed[i] == 0 && processes[i].arrival_time <= current_time && processes[i].priority < max_priority) {
                max_priority = processes[i].priority;
                highest_priority = i;
            }
        }
        
        if (highest_priority == -1) {
            current_time++;
            continue;
        }
        
        // Set response time if not already set
        if (processes[highest_priority].response_time == -1) {
            processes[highest_priority].response_time = current_time - processes[highest_priority].arrival_time;
        }
        
        // Execute the highest priority process
        current_time += processes[highest_priority].burst_time;
        
        // Update completion time
        processes[highest_priority].completion_time = current_time;
        
        // Calculate turnaround time and waiting time
        processes[highest_priority].turnaround_time = processes[highest_priority].completion_time - processes[highest_priority].arrival_time;
        processes[highest_priority].waiting_time = processes[highest_priority].turnaround_time - processes[highest_priority].burst_time;
        
        is_completed[highest_priority] = 1;
        completed++;
    }
    
    free(is_completed);
}

void round_robin(Process processes[], int n, int quantum) {
    int current_time = 0, completed = 0;
    int* is_completed = (int*)calloc(n, sizeof(int));
    
    // Sort processes by arrival time
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (processes[j].arrival_time > processes[j + 1].arrival_time) {
                Process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
    
    // Initialize ready queue
    int* queue = (int*)malloc(n * sizeof(int));
    int front = 0, rear = 0;
    
    // Add first process to queue
    queue[rear] = 0;
    rear = (rear + 1) % n;
    
    while (completed != n) {
        if (front == rear) {  // Queue is empty
            current_time++;
            
            // Check if any new process arrived
            for (int i = 0; i < n; i++) {
                if (is_completed[i] == 0 && processes[i].arrival_time <= current_time) {
                    // Add to queue
                    queue[rear] = i;
                    rear = (rear + 1) % n;
                }
            }
            
            continue;
        }
        
        // Get process from queue
        int process_idx = queue[front];
        front = (front + 1) % n;
        
        // Set response time if this is the first time the process is running
        if (!processes[process_idx].started) {
            processes[process_idx].response_time = current_time - processes[process_idx].arrival_time;
            processes[process_idx].started = true;
        }
        
        // Execute process for quantum time or until it's complete
        int execution_time = processes[process_idx].remaining_time < quantum ? processes[process_idx].remaining_time : quantum;
        processes[process_idx].remaining_time -= execution_time;
        current_time += execution_time;
        
        // Check if any new process arrived during execution
        for (int i = 0; i < n; i++) {
            if (is_completed[i] == 0 && i != process_idx && processes[i].arrival_time <= current_time && 
                processes[i].arrival_time > current_time - execution_time) {
                // Add to queue
                queue[rear] = i;
                rear = (rear + 1) % n;
            }
        }
        
        // If process is complete
        if (processes[process_idx].remaining_time == 0) {
            // Update completion time
            processes[process_idx].completion_time = current_time;
            
            // Calculate turnaround time and waiting time
            processes[process_idx].turnaround_time = processes[process_idx].completion_time - processes[process_idx].arrival_time;
            processes[process_idx].waiting_time = processes[process_idx].turnaround_time - processes[process_idx].burst_time;
            
            is_completed[process_idx] = 1;
            completed++;
        } else {
            // Add process back to queue
            queue[rear] = process_idx;
            rear = (rear + 1) % n;
        }
    }
    
    free(is_completed);
    free(queue);
}

void calculate_metrics(Process processes[], int n, double *cpu_util, double *avg_waiting, double *avg_turnaround, double *avg_response) {
    int i;
    int total_burst_time = 0;
    int max_completion_time = 0;
    double total_waiting_time = 0;
    double total_turnaround_time = 0;
    double total_response_time = 0;
    
    for (i = 0; i < n; i++) {
        total_burst_time += processes[i].burst_time;
        if (processes[i].completion_time > max_completion_time) {
            max_completion_time = processes[i].completion_time;
        }
        total_waiting_time += processes[i].waiting_time;
        total_turnaround_time += processes[i].turnaround_time;
        total_response_time += processes[i].response_time;
    }
    
    *cpu_util = ((double)total_burst_time / max_completion_time) * 100;
    *avg_waiting = total_waiting_time / n;
    *avg_turnaround = total_turnaround_time / n;
    *avg_response = total_response_time / n;
}

void print_gantt_chart(Process processes[], int n) {
    // Implementation of Gantt chart visualization
    // This is a simple version that works for FCFS and SJF
    printf("\nGantt Chart:\n");
    
    int current_time = 0;
    for (int i = 0; i < n; i++) {
        if (current_time < processes[i].arrival_time) {
            printf("| IDLE (%d-%d) ", current_time, processes[i].arrival_time);
            current_time = processes[i].arrival_time;
        }
        printf("| P%d (%d-%d) ", processes[i].id, current_time, processes[i].completion_time);
        current_time = processes[i].completion_time;
    }
    printf("|\n");
}

void write_process_data(Process processes[], int n, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening process data file.\n");
        return;
    }
    
    // Write LaTeX preamble
    fprintf(file, "\\documentclass{article}\n");
    fprintf(file, "\\usepackage{booktabs, longtable}\n\n");
    fprintf(file, "\\begin{document}\n\n");
    
    // Begin longtable environment
    fprintf(file, "\\begin{longtable}{ccccc}\n");
    fprintf(file, "\\toprule\n");
    fprintf(file, "Process ID & Arrival Time & Burst Time & Priority & Deadline \\\\\n");
    fprintf(file, "\\midrule\n");
    fprintf(file, "\\endfirsthead\n\n");
    
    // Add header for continuation pages
    fprintf(file, "\\toprule\n");
    fprintf(file, "Process ID & Arrival Time & Burst Time & Priority & Deadline \\\\\n");
    fprintf(file, "\\midrule\n");
    fprintf(file, "\\endhead\n\n");
    
    // Write process data
    for (int i = 0; i < n; i++) {
        fprintf(file, "P%d & %d & %d & %d & %d \\\\\n", 
                processes[i].id, processes[i].arrival_time, 
                processes[i].burst_time, processes[i].priority, 
                processes[i].deadline);
    }
    
    // End the table
    fprintf(file, "\\bottomrule\n");
    fprintf(file, "\\end{longtable}\n\n");
    
    // End document
    fprintf(file, "\\end{document}\n");
    
    fclose(file);
}

void write_results_to_file(Process processes[], int n, const char* algo_name, int quantum, FILE* output_file) {
    double cpu_util, avg_waiting, avg_turnaround, avg_response;
    calculate_metrics(processes, n, &cpu_util, &avg_waiting, &avg_turnaround, &avg_response);
    
    fprintf(output_file, "\\subsection{%s", algo_name);
    if (quantum > 0) {
        fprintf(output_file, " (Quantum = %d)", quantum);
    }
    fprintf(output_file, "}\n");
    
    // Write process metrics table
    fprintf(output_file, "\\begin{longtable}{cccccc}\n");
    fprintf(output_file, "\\toprule\n");
    fprintf(output_file, "Process ID & Completion Time & Waiting Time & Turnaround Time & Response Time \\\\\n");
    fprintf(output_file, "\\midrule\n");
    
    for (int i = 0; i < n; i++) {
        fprintf(output_file, "P%d & %d & %d & %d & %d \\\\\n", 
                processes[i].id, processes[i].completion_time, 
                processes[i].waiting_time, processes[i].turnaround_time, 
                processes[i].response_time);
    }
    
    fprintf(output_file, "\\bottomrule\n");
    fprintf(output_file, "\\end{longtable}\n");
    
    // Write performance metrics
    fprintf(output_file, "\\textbf{Performance Metrics:}\n");
    fprintf(output_file, "\\begin{itemize}\n");
    fprintf(output_file, "\\item CPU Utilization: %.2f\\%%\n", cpu_util);
    fprintf(output_file, "\\item Average Waiting Time: %.2f\n", avg_waiting);
    fprintf(output_file, "\\item Average Turnaround Time: %.2f\n", avg_turnaround);
    fprintf(output_file, "\\item Average Response Time: %.2f\n", avg_response);
    fprintf(output_file, "\\end{itemize}\n\n");
    
    fprintf(output_file, "\\newpage\n");  // Start new page for next algorithm
}

void print_results(Process processes[], int n, const char* algo_name, int quantum) {
    double cpu_util, avg_waiting, avg_turnaround, avg_response;
    calculate_metrics(processes, n, &cpu_util, &avg_waiting, &avg_turnaround, &avg_response);
    
    printf("\n========== %s", algo_name);
    if (quantum > 0) {
        printf(" (Quantum = %d)", quantum);
    }
    printf(" ==========\n");
    
    printf("Process ID | Completion Time | Waiting Time | Turnaround Time | Response Time\n");
    printf("--------------------------------------------------------------------------\n");
    
    for (int i = 0; i < n && i < 10; i++) {  // Show first 10 processes only on terminal
        printf("P%-8d | %-15d | %-11d | %-14d | %-11d\n", 
               processes[i].id, processes[i].completion_time, 
               processes[i].waiting_time, processes[i].turnaround_time, 
               processes[i].response_time);
    }
    
    if (n > 10) {
        printf("... and %d more processes (see output file for complete results)\n", n - 10);
    }
    
    printf("\nCPU Utilization: %.2f%%\n", cpu_util);
    printf("Average Waiting Time: %.2f\n", avg_waiting);
    printf("Average Turnaround Time: %.2f\n", avg_turnaround);
    printf("Average Response Time: %.2f\n", avg_response);
    
    // Print simple Gantt chart for first few processes
    if (n <= 10) {
        print_gantt_chart(processes, n);
    }
}

void print_comparison_table(double metrics[][4], const char* algo_names[], int algo_count) {
    printf("\n========== Comparison of Algorithms ==========\n");
    printf("Algorithm | CPU Utilization | Avg Waiting Time | Avg Turnaround Time | Avg Response Time\n");
    printf("----------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < algo_count; i++) {
        printf("%-10s | %-15.2f | %-15.2f | %-18.2f | %-15.2f\n", 
               algo_names[i], metrics[i][0], metrics[i][1], metrics[i][2], metrics[i][3]);
    }
}

void write_comparison_table(double metrics[][4], const char* algo_names[], int algo_count, FILE* output_file) {
    fprintf(output_file, "\\section{Comparison of Algorithms}\n");
    fprintf(output_file, "\\begin{longtable}{ccccc}\n");
    fprintf(output_file, "\\toprule\n");
    fprintf(output_file, "Algorithm & CPU Utilization (\\%%) & Avg Waiting Time & Avg Turnaround Time & Avg Response Time \\\\\n");
    fprintf(output_file, "\\midrule\n");
    
    for (int i = 0; i < algo_count; i++) {
        fprintf(output_file, "%s & %.2f & %.2f & %.2f & %.2f \\\\\n", 
                algo_names[i], metrics[i][0], metrics[i][1], metrics[i][2], metrics[i][3]);
    }
    
    fprintf(output_file, "\\bottomrule\n");
    fprintf(output_file, "\\end{longtable}\n");
}

void write_gantt_chart(Process processes[], int n, const char* algo_name, FILE* output_file) {
    fprintf(output_file, "\\begin{figure}[h]\n");
    fprintf(output_file, "\\centering\n");
    fprintf(output_file, "\\begin{ganttchart}[%s\n", 
            "vgrid={*{1}{draw=black!20, dotted}},\n"
            "hgrid={*{1}{draw=black!20, dotted}},\n"
            "title label anchor/.style={below=-1.6ex},\n"
            "title left shift=.05,\n"
            "title right shift=-.05,\n"
            "title height=1,\n"
            "bar/.append style={draw=none, fill=blue!40},\n"
            "bar height=.6,\n"
            "bar label font=\\normalsize,\n"
            "y unit title=0.5cm,\n"
            "y unit chart=0.7cm");
    
    // Find max completion time
    int max_time = 0;
    for (int i = 0; i < n; i++) {
        if (processes[i].completion_time > max_time) {
            max_time = processes[i].completion_time;
        }
    }
    
    fprintf(output_file, "]{0}{%d}\n", max_time);
    
    // Print title
    fprintf(output_file, "\\ganttitle{%s}{%d} \\\\\n", algo_name, max_time);
    
    // Create an array to track process execution at each time unit
    int* timeline = (int*)calloc(max_time, sizeof(int));
    for (int i = 0; i < n; i++) {
        for (int t = processes[i].arrival_time; t < processes[i].completion_time; t++) {
            timeline[t] = processes[i].id;
        }
    }
    
    // Print process bars with continuous segments
    int current_proc = timeline[0];
    int start_time = 0;
    
    for (int t = 1; t <= max_time; t++) {
        if (t == max_time || timeline[t] != current_proc) {
            if (current_proc != 0) {  // Skip idle times
                fprintf(output_file, "\\ganttbar{P%d}{%d}{%d} \\\\\n",
                        current_proc, start_time, t);
            }
            if (t < max_time) {
                current_proc = timeline[t];
                start_time = t;
            }
        }
    }
    
    free(timeline);
    
    fprintf(output_file, "\\end{ganttchart}\n");
    fprintf(output_file, "\\caption{Gantt Chart for %s}\n", algo_name);
    fprintf(output_file, "\\end{figure}\n\\newpage\n\n");
}