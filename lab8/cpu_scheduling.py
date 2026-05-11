import random
import time
import sys
import os
import matplotlib.pyplot as plt
import numpy as np
from tabulate import tabulate

class Process:
    def __init__(self, pid, arrival_time, burst_time, priority=None, deadline=None):
        self.pid = pid
        self.arrival_time = arrival_time
        self.burst_time = burst_time
        self.remaining_time = burst_time
        self.priority = priority
        self.deadline = deadline
        self.start_time = None
        self.completion_time = None
        self.waiting_time = None
        self.turnaround_time = None
        self.response_time = None
        self.first_execution = None

    def __str__(self):
        return f"P{self.pid} (Arrival: {self.arrival_time}, Burst: {self.burst_time}, Priority: {self.priority})"


class CPUScheduler:
    def __init__(self, num_processes, seed=None):
        self.num_processes = num_processes
        if seed:
            random.seed(seed)
        self.processes = self.generate_processes()
        self.gantt_chart = []
        
    def generate_processes(self):
        processes = []
        for i in range(self.num_processes):
            arrival_time = random.randint(0, 20)
            burst_time = random.randint(1, 20)
            priority = random.randint(1, 10)
            deadline = arrival_time + burst_time + random.randint(5, 30)
            processes.append(Process(i+1, arrival_time, burst_time, priority, deadline))
        return processes
    
    def reset_processes(self):
        for p in self.processes:
            p.remaining_time = p.burst_time
            p.start_time = None
            p.completion_time = None
            p.waiting_time = None
            p.turnaround_time = None
            p.response_time = None
            p.first_execution = None
        self.gantt_chart = []
        
    def calculate_metrics(self):
        total_waiting_time = 0
        total_turnaround_time = 0
        total_response_time = 0
        
        for p in self.processes:
            if p.completion_time is None or p.start_time is None:
                continue
                
            p.turnaround_time = p.completion_time - p.arrival_time
            p.waiting_time = p.turnaround_time - p.burst_time
            p.response_time = p.first_execution - p.arrival_time
            
            total_waiting_time += p.waiting_time
            total_turnaround_time += p.turnaround_time
            total_response_time += p.response_time
            
        avg_waiting_time = total_waiting_time / self.num_processes
        avg_turnaround_time = total_turnaround_time / self.num_processes
        avg_response_time = total_response_time / self.num_processes
        
        # Calculate CPU utilization
        if self.gantt_chart:
            total_execution_time = self.gantt_chart[-1][1]  # End time of last process
            idle_time = 0
            
            for i in range(1, len(self.gantt_chart)):
                if self.gantt_chart[i][0] != 0:  # Not idle
                    idle_gap = self.gantt_chart[i][0] - self.gantt_chart[i-1][1]
                    if idle_gap > 0:
                        idle_time += idle_gap
            
            cpu_utilization = ((total_execution_time - idle_time) / total_execution_time) * 100
        else:
            cpu_utilization = 0
            
        return {
            'avg_waiting_time': avg_waiting_time,
            'avg_turnaround_time': avg_turnaround_time,
            'avg_response_time': avg_response_time,
            'cpu_utilization': cpu_utilization,
            'process_metrics': [(p.pid, p.waiting_time, p.response_time, p.turnaround_time) for p in self.processes]
        }
    
    def fcfs(self):
        self.reset_processes()
        ready_queue = sorted(self.processes, key=lambda p: (p.arrival_time, p.pid))
        current_time = 0
        
        for p in ready_queue:
            if current_time < p.arrival_time:
                # CPU is idle
                self.gantt_chart.append((0, p.arrival_time))
                current_time = p.arrival_time
            
            p.first_execution = current_time
            p.start_time = current_time
            current_time += p.burst_time
            p.completion_time = current_time
            
            self.gantt_chart.append((p.pid, current_time))
            
        return self.calculate_metrics()
    
    def sjf_non_preemptive(self):
        self.reset_processes()
        # In SJF, we consider all processes arrive at time 0
        for p in self.processes:
            p.arrival_time = 0
            
        remaining_processes = self.processes.copy()
        current_time = 0
        
        while remaining_processes:
            eligible = [p for p in remaining_processes if p.arrival_time <= current_time]
            
            if not eligible:
                # No eligible process, advance time to next arrival
                next_arrival = min(p.arrival_time for p in remaining_processes)
                self.gantt_chart.append((0, next_arrival))
                current_time = next_arrival
                continue
                
            # Select process with shortest burst time
            selected = min(eligible, key=lambda p: p.burst_time)
            
            if selected.first_execution is None:
                selected.first_execution = current_time
            selected.start_time = current_time
            current_time += selected.burst_time
            selected.completion_time = current_time
            
            self.gantt_chart.append((selected.pid, current_time))
            remaining_processes.remove(selected)
            
        return self.calculate_metrics()
    
    def srtn(self):
        self.reset_processes()
        current_processes = self.processes.copy()
        current_time = 0
        remaining_processes = len(current_processes)
        
        # Sort by arrival time first to find the initial time
        if current_processes:
            current_time = min(p.arrival_time for p in current_processes)
            
        while remaining_processes > 0:
            eligible = [p for p in current_processes if p.arrival_time <= current_time and p.remaining_time > 0]
            
            if not eligible:
                # No eligible process, advance time to next arrival
                next_arrivals = [p for p in current_processes if p.arrival_time > current_time and p.remaining_time > 0]
                if not next_arrivals:
                    break
                next_arrival = min(next_arrivals, key=lambda p: p.arrival_time)
                self.gantt_chart.append((0, next_arrival.arrival_time))
                current_time = next_arrival.arrival_time
                continue
                
            # Select process with shortest remaining time
            selected = min(eligible, key=lambda p: p.remaining_time)
            
            # Find when the next event occurs (process arrival or completion)
            next_arrivals = [p for p in current_processes if p.arrival_time > current_time and p.remaining_time > 0]
            time_until_next_arrival = min([p.arrival_time for p in next_arrivals]) - current_time if next_arrivals else float('inf')
            
            execution_time = min(selected.remaining_time, time_until_next_arrival)
            
            if selected.first_execution is None:
                selected.first_execution = current_time
                selected.start_time = current_time
                
            if execution_time == selected.remaining_time:
                # Process completes
                current_time += execution_time
                selected.remaining_time = 0
                selected.completion_time = current_time
                remaining_processes -= 1
            else:
                # Process interrupted by arrival
                current_time += execution_time
                selected.remaining_time -= execution_time
                
            self.gantt_chart.append((selected.pid, current_time))
            
        return self.calculate_metrics()
    
    def round_robin(self, quantum=4):
        self.reset_processes()
        ready_queue = []
        remaining_processes = self.processes.copy()
        current_time = 0
        remaining_count = len(remaining_processes)
        
        # Sort processes by arrival time
        remaining_processes.sort(key=lambda p: p.arrival_time)
        
        while remaining_count > 0:
            # Add newly arrived processes to the ready queue
            while remaining_processes and remaining_processes[0].arrival_time <= current_time:
                ready_queue.append(remaining_processes.pop(0))
                
            if not ready_queue:
                # If ready queue is empty, advance time to the next arrival
                if remaining_processes:
                    self.gantt_chart.append((0, remaining_processes[0].arrival_time))
                    current_time = remaining_processes[0].arrival_time
                    continue
                else:
                    break
                    
            # Get the next process from ready queue
            current_process = ready_queue.pop(0)
            
            if current_process.first_execution is None:
                current_process.first_execution = current_time
                current_process.start_time = current_time
                
            # Execute for quantum time or until completion
            execution_time = min(quantum, current_process.remaining_time)
            current_time += execution_time
            current_process.remaining_time -= execution_time
            
            self.gantt_chart.append((current_process.pid, current_time))
            
            # Add newly arrived processes that came during execution
            while remaining_processes and remaining_processes[0].arrival_time <= current_time:
                ready_queue.append(remaining_processes.pop(0))
                
            # If process is not finished, put it back in the ready queue
            if current_process.remaining_time > 0:
                ready_queue.append(current_process)
            else:
                # Process is complete
                current_process.completion_time = current_time
                remaining_count -= 1
                
        return self.calculate_metrics()
    
    def priority_non_preemptive(self):
        self.reset_processes()
        ready_queue = []
        remaining_processes = sorted(self.processes.copy(), key=lambda p: p.arrival_time)
        current_time = 0
        
        while remaining_processes or ready_queue:
            # Add newly arrived processes to the ready queue
            while remaining_processes and remaining_processes[0].arrival_time <= current_time:
                ready_queue.append(remaining_processes.pop(0))
                
            if not ready_queue:
                # If ready queue is empty, advance time to the next arrival
                if remaining_processes:
                    self.gantt_chart.append((0, remaining_processes[0].arrival_time))
                    current_time = remaining_processes[0].arrival_time
                    continue
                else:
                    break
                    
            # Select process with highest priority (lower value means higher priority)
            ready_queue.sort(key=lambda p: p.priority)
            current_process = ready_queue.pop(0)
            
            if current_process.first_execution is None:
                current_process.first_execution = current_time
                
            current_process.start_time = current_time
            current_time += current_process.burst_time
            current_process.completion_time = current_time
            
            self.gantt_chart.append((current_process.pid, current_time))
                
        return self.calculate_metrics()
    
    def priority_preemptive(self):
        self.reset_processes()
        current_processes = self.processes.copy()
        current_time = 0
        remaining_processes = len(current_processes)
        
        # Sort by arrival time first to find the initial time
        if current_processes:
            current_time = min(p.arrival_time for p in current_processes)
            
        while remaining_processes > 0:
            eligible = [p for p in current_processes if p.arrival_time <= current_time and p.remaining_time > 0]
            
            if not eligible:
                # No eligible process, advance time to next arrival
                next_arrivals = [p for p in current_processes if p.arrival_time > current_time and p.remaining_time > 0]
                if not next_arrivals:
                    break
                next_arrival = min(next_arrivals, key=lambda p: p.arrival_time)
                self.gantt_chart.append((0, next_arrival.arrival_time))
                current_time = next_arrival.arrival_time
                continue
                
            # Select process with highest priority (lower value means higher priority)
            selected = min(eligible, key=lambda p: p.priority)
            
            # Find when the next event occurs (process arrival or completion)
            next_arrivals = [p for p in current_processes if p.arrival_time > current_time and p.remaining_time > 0]
            time_until_next_arrival = min([p.arrival_time for p in next_arrivals]) - current_time if next_arrivals else float('inf')
            
            execution_time = min(selected.remaining_time, time_until_next_arrival)
            
            if selected.first_execution is None:
                selected.first_execution = current_time
                selected.start_time = current_time
                
            if execution_time == selected.remaining_time:
                # Process completes
                current_time += execution_time
                selected.remaining_time = 0
                selected.completion_time = current_time
                remaining_processes -= 1
            else:
                # Process interrupted by arrival
                current_time += execution_time
                selected.remaining_time -= execution_time
                
            self.gantt_chart.append((selected.pid, current_time))
            
        return self.calculate_metrics()
    
    def draw_gantt_chart(self, algorithm_name):
        if not self.gantt_chart:
            return
            
        fig, ax = plt.subplots(figsize=(12, 6))
        
        # Extract the process IDs and the corresponding time intervals
        process_ids = [entry[0] for entry in self.gantt_chart]
        end_times = [entry[1] for entry in self.gantt_chart]
        start_times = [0] + end_times[:-1]
        durations = [end - start for start, end in zip(start_times, end_times)]
        
        # Create colors for processes
        colors = plt.cm.viridis(np.linspace(0, 1, max(process_ids) + 1))
        
        y_pos = 0
        for i, (pid, duration) in enumerate(zip(process_ids, durations)):
            if duration <= 0:
                continue
                
            if pid == 0:  # Idle time
                color = 'white'
                label = 'Idle'
            else:
                color = colors[pid]
                label = f'P{pid}'
                
            ax.barh(y_pos, duration, left=start_times[i], height=0.5, 
                    color=color, edgecolor='black', alpha=0.7)
            
            # Add text labels in the middle of each bar
            text_x = start_times[i] + duration / 2
            ax.text(text_x, y_pos, label, ha='center', va='center')
            
            # Add start and end times at the edges of each bar
            ax.text(start_times[i], y_pos - 0.25, f'{start_times[i]}', ha='center', va='top', fontsize=8)
            if i == len(process_ids) - 1 or process_ids[i] != process_ids[i+1]:
                ax.text(end_times[i], y_pos - 0.25, f'{end_times[i]}', ha='center', va='top', fontsize=8)
        
        ax.set_yticks([])
        ax.set_xlabel('Time')
        ax.set_title(f'Gantt Chart - {algorithm_name}')
        ax.grid(axis='x', linestyle='--', alpha=0.7)
        
        plt.tight_layout()
        return fig
    
    def write_results_to_file(self, file_path, algorithm_name, metrics, quantum=None):
        with open(file_path, 'a') as f:
            f.write(f"\n{'='*80}\n")
            if quantum:
                f.write(f"RESULTS FOR {algorithm_name} (Quantum = {quantum})\n")
            else:
                f.write(f"RESULTS FOR {algorithm_name}\n")
            f.write(f"{'='*80}\n\n")
            
            f.write(f"CPU Utilization: {metrics['cpu_utilization']:.2f}%\n\n")
            
            # Process details
            f.write("PROCESS DETAILS:\n")
            f.write("-" * 75 + "\n")
            f.write(f"{'PID':<10}{'Waiting Time':<20}{'Response Time':<20}{'Turnaround Time':<20}\n")
            f.write("-" * 75 + "\n")
            
            for pid, wt, rt, tat in metrics['process_metrics']:
                f.write(f"{pid:<10}{wt:<20}{rt:<20}{tat:<20}\n")
                
            f.write("-" * 75 + "\n")
            f.write(f"Average:  {metrics['avg_waiting_time']:<18.2f}{metrics['avg_response_time']:<20.2f}{metrics['avg_turnaround_time']:<20.2f}\n")
            f.write("\n\n")
            
    def write_process_data_to_file(self, file_path):
        with open(file_path, 'w') as f:
            f.write("\\begin{tabular}{|c|c|c|c|c|}\n")
            f.write("\\hline\n")
            f.write("PID & Arrival Time & Burst Time & Priority & Deadline \\\\\n")
            f.write("\\hline\n")
            
            for p in self.processes:
                f.write(f"{p.pid} & {p.arrival_time} & {p.burst_time} & {p.priority} & {p.deadline} \\\\\n")
                
            f.write("\\hline\n")
            f.write("\\end{tabular}\n")
            
    def write_comparison_table(self, file_path, results):
        with open(file_path, 'a') as f:
            f.write(f"\n{'='*80}\n")
            f.write("ALGORITHM COMPARISON\n")
            f.write(f"{'='*80}\n\n")
            
            # Table header
            f.write(f"{'Algorithm':<25}{'CPU Util (%)':<15}{'Avg Wait Time':<20}{'Avg Response':<20}{'Avg Turnaround':<20}\n")
            f.write("-" * 100 + "\n")
            
            # Table body
            for algo, metrics in results.items():
                f.write(f"{algo:<25}{metrics['cpu_utilization']:<15.2f}{metrics['avg_waiting_time']:<20.2f}{metrics['avg_response_time']:<20.2f}{metrics['avg_turnaround_time']:<20.2f}\n")
                
            f.write("\n\n")
    
    def run_all_algorithms(self, output_file="output.txt", data_file="process_data.tex"):
        # Clear output file if it exists
        open(output_file, 'w').close()
        
        # Write process data to file
        self.write_process_data_to_file(data_file)
        
        results = {}
        
        # FCFS
        results["FCFS"] = self.fcfs()
        self.write_results_to_file(output_file, "FCFS", results["FCFS"])
        self.draw_gantt_chart("FCFS").savefig("gantt_fcfs.png")
        
        # SJF
        results["SJF (Non-Preemptive)"] = self.sjf_non_preemptive()
        self.write_results_to_file(output_file, "SJF (Non-Preemptive)", results["SJF (Non-Preemptive)"])
        self.draw_gantt_chart("SJF (Non-Preemptive)").savefig("gantt_sjf.png")
        
        # SRTN (Preemptive SJF)
        results["SRTN (Preemptive SJF)"] = self.srtn()
        self.write_results_to_file(output_file, "SRTN (Preemptive SJF)", results["SRTN (Preemptive SJF)"])
        self.draw_gantt_chart("SRTN (Preemptive SJF)").savefig("gantt_srtn.png")
        
        # Priority Non-Preemptive
        results["Priority (Non-Preemptive)"] = self.priority_non_preemptive()
        self.write_results_to_file(output_file, "Priority (Non-Preemptive)", results["Priority (Non-Preemptive)"])
        self.draw_gantt_chart("Priority (Non-Preemptive)").savefig("gantt_priority_np.png")
        
        # Priority Preemptive
        results["Priority (Preemptive)"] = self.priority_preemptive()
        self.write_results_to_file(output_file, "Priority (Preemptive)", results["Priority (Preemptive)"])
        self.draw_gantt_chart("Priority (Preemptive)").savefig("gantt_priority_p.png")
        
        # Round Robin with different quantum sizes
        quantum_sizes = [2, 4, 8]
        for q in quantum_sizes:
            results[f"Round Robin (q={q})"] = self.round_robin(q)
            self.write_results_to_file(output_file, "Round Robin", results[f"Round Robin (q={q})"], q)
            self.draw_gantt_chart(f"Round Robin (q={q})").savefig(f"gantt_rr_q{q}.png")
            
        # Write comparison table
        self.write_comparison_table(output_file, results)
        
        return results
        
    def run_single_algorithm(self, algorithm, output_file="output.txt", data_file="process_data.tex"):
        # Clear output file if it exists
        open(output_file, 'w').close()
        
        # Write process data to file
        self.write_process_data_to_file(data_file)
        
        results = {}
        
        if algorithm == "FCFS" or algorithm == "1":
            results["FCFS"] = self.fcfs()
            self.write_results_to_file(output_file, "FCFS", results["FCFS"])
            self.draw_gantt_chart("FCFS").savefig("gantt_fcfs.png")
            
        elif algorithm == "RR" or algorithm == "2":
            quantum_sizes = [2, 4, 8]
            for q in quantum_sizes:
                results[f"Round Robin (q={q})"] = self.round_robin(q)
                self.write_results_to_file(output_file, "Round Robin", results[f"Round Robin (q={q})"], q)
                self.draw_gantt_chart(f"Round Robin (q={q})").savefig(f"gantt_rr_q{q}.png")
                
        elif algorithm == "SJF" or algorithm == "3":
            results["SJF (Non-Preemptive)"] = self.sjf_non_preemptive()
            self.write_results_to_file(output_file, "SJF (Non-Preemptive)", results["SJF (Non-Preemptive)"])
            self.draw_gantt_chart("SJF (Non-Preemptive)").savefig("gantt_sjf.png")
            
        elif algorithm == "SRTN" or algorithm == "4":
            results["SRTN (Preemptive SJF)"] = self.srtn()
            self.write_results_to_file(output_file, "SRTN (Preemptive SJF)", results["SRTN (Preemptive SJF)"])
            self.draw_gantt_chart("SRTN (Preemptive SJF)").savefig("gantt_srtn.png")
            
        elif algorithm == "Priority" or algorithm == "5":
            # Run both preemptive and non-preemptive
            results["Priority (Non-Preemptive)"] = self.priority_non_preemptive()
            self.write_results_to_file(output_file, "Priority (Non-Preemptive)", results["Priority (Non-Preemptive)"])
            self.draw_gantt_chart("Priority (Non-Preemptive)").savefig("gantt_priority_np.png")
            
            results["Priority (Preemptive)"] = self.priority_preemptive()
            self.write_results_to_file(output_file, "Priority (Preemptive)", results["Priority (Preemptive)"])
            self.draw_gantt_chart("Priority (Preemptive)").savefig("gantt_priority_p.png")
            
        else:
            print(f"Unknown algorithm: {algorithm}")
            
        # Write comparison table
        if len(results) > 1:
            self.write_comparison_table(output_file, results)
            
        return results


def main():
    print("Hi! Welcome to CPU Scheduling Simulator. Please give me required parameters.")
    print("Scheduling algorithm – (1) FCFS (2) RR (3) SJF (4) SRTN (5) Priority (6) All")
    
    algorithm = input().strip().upper()
    
    print("No. of Processes in the system: ", end="")
    num_processes = int(input().strip())
    
    student_id = "12345"  # Replace with your student ID
    output_file = "output.txt"
    data_file = f"process_{student_id}_data.tex"
    
    print("Wait.... Generating Schedules...")
    
    scheduler = CPUScheduler(num_processes)
    
    if algorithm == "ALL" or algorithm == "6":
        scheduler.run_all_algorithms(output_file, data_file)
    else:
        scheduler.run_single_algorithm(algorithm, output_file, data_file)
        
    print(f"DONE. Please check output file {output_file} for all the results.")


if __name__ == "__main__":
    main()