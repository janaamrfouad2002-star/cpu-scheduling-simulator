#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
#include <cstring>
#include <sstream>
#include <climits>
#include <map>
#define MAX_PROCESSES 100
#define MAX_TIME 100
using namespace std;

struct Process {
    char name;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int finish_time;
    int turnaround_time;
    float normalized_turnaround;
    int priority;
    int current_queue;
    int lastexist;
    int waiting_time;
};

// Comparison functions for priority queues
struct CompareArrival {
    bool operator()(const Process& a, const Process& b) {
        return a.arrival_time > b.arrival_time;
    }
};

struct CompareBurst {
    bool operator()(const Process& a, const Process& b) {
        return a.burst_time > b.burst_time;
    }
};

struct CompareRemaining {
    bool operator()(const Process& a, const Process& b) {
        return a.remaining_time > b.remaining_time;
    }
};
void print_timeline(const char* policy, int total_time, int num_processes, Process processes[], char timeline[][MAX_TIME]) {

 int padding = 5 - strlen(policy);  // 5 is the base padding we want
    std::cout << policy;
    for (int i = 0; i < padding; i++) {
        std::cout << " ";
    }


    // Print time markers
    for (int i = 0; i <= total_time; i++) {
        std::cout << " " << i % 10;
    }
    std::cout << " " << "\n------------------------------------------------\n";

    // Print timeline for each process
    for (int i = 0; i < num_processes; i++) {
        std::cout << processes[i].name << "     ";
        for (int j = 0; j < total_time; j++) {  // Changed <= to <
            std::cout << "|" << timeline[i][j];
        }
        std::cout << "| \n";  // Only one final vertical bar
    }

    std::cout << "------------------------------------------------\n\n";
}

void print_stats(const char* policy, int num_processes, Process processes[]) {
    float total_turnaround = 0;
    float total_norm_turn = 0;

    // Print policy header
    std::cout << policy << "\n";

    // Process header
    std::cout << "Process    |";
    for (int i = 0; i < num_processes; i++) {
        std::cout << "  " << processes[i].name << "  |";
    }
    std::cout << "\n";

    // Arrival times
    std::cout << "Arrival    |";
    for (int i = 0; i < num_processes; i++) {
        std::cout << "  " << processes[i].arrival_time << "  |";
    }
    std::cout << "\n";

    // Service (burst) times
    std::cout << "Service    |";
    for (int i = 0; i < num_processes; i++) {
        std::cout << "  " << processes[i].burst_time << "  |";
    }
    std::cout << " Mean|\n";

    // Finish times
    std::cout << "Finish     |";
    for (int i = 0; i < num_processes; i++) {
        std::cout << (processes[i].finish_time < 10 ? "  " : " ") << processes[i].finish_time << "  |";
    }
    std::cout << "-----|\n";

    // Turnaround times
    std::cout << "Turnaround |";
    for (int i = 0; i < num_processes; i++) {
        processes[i].turnaround_time = processes[i].finish_time - processes[i].arrival_time;
        total_turnaround += processes[i].turnaround_time;
        std::cout << (processes[i].turnaround_time < 10 ? "  " : " ") << processes[i].turnaround_time << "  |";
    }

    // Dynamically align Turnaround average
    std::cout << (total_turnaround / num_processes < 10 ? " " : "") 
              << std::fixed << std::setprecision(2) << total_turnaround / num_processes << "|\n";

    // Normalized turnaround times
    std::cout << "NormTurn   |";
    for (int i = 0; i < num_processes; i++) {
        processes[i].normalized_turnaround = static_cast<float>(processes[i].turnaround_time) / processes[i].burst_time;
        total_norm_turn += processes[i].normalized_turnaround;
        std::cout << (processes[i].normalized_turnaround < 10 ? " " : "") 
                  << std::fixed << std::setprecision(2) << processes[i].normalized_turnaround << "|";
    }

    // Dynamically align NormTurn average
std::cout << (total_norm_turn / num_processes < 10 ? " " : "") 
          << std::fixed << std::setprecision(2) << total_norm_turn / num_processes << "|\n\n";

}


// 1. FCFS Implementation
void fcfs(bool stats_mode, int total_time, int num_processes, Process processes[]) {
    std::priority_queue<Process, std::vector<Process>, CompareArrival> pq;
    for (int i = 0; i < num_processes; i++) {
        pq.push(processes[i]);
    }

    if (stats_mode) {
        int current_time = 0;
        int idx = 0;
        while (!pq.empty()) {
            Process p = pq.top();
            pq.pop();
            
            current_time = std::max(current_time, p.arrival_time);
            current_time += p.burst_time;
            processes[idx].finish_time = current_time;
            idx++;
        }
        print_stats("FCFS", num_processes, processes);
    } else {
        char timeline[MAX_PROCESSES][MAX_TIME];
        memset(timeline, ' ', sizeof(timeline));
        
        std::vector<Process> process_state(processes, processes + num_processes);
        Process* current_process = nullptr;
        int current_time = 0;
        size_t next_process = 0;

        while (current_time <= total_time) {
            // Select next process if none is running
            if (current_process == nullptr && next_process < process_state.size()) {
                if (process_state[next_process].arrival_time <= current_time) {
                    current_process = &process_state[next_process];
                    next_process++;
                }
            }

            // Mark timeline
            for (int i = 0; i < num_processes; i++) {
                if (process_state[i].remaining_time > 0 && 
                    process_state[i].arrival_time <= current_time) {
                    if (&process_state[i] == current_process) {
                        timeline[i][current_time] = '*';
                    } else {
                        timeline[i][current_time] = '.';
                    }
                }
            }

            // Execute current process
            if (current_process != nullptr) {
                current_process->remaining_time--;
                if (current_process->remaining_time == 0) {
                    current_process = nullptr;
                }
            }

            current_time++;
        }

        print_timeline("FCFS", total_time, num_processes, processes, timeline);
    }

}
void round_robin(bool stats_mode, int quantum, int total_time, int num_processes, Process processes[]) {
    std::queue<Process> start_queue;
    std::queue<Process> ready_queue;
    std::queue<Process> finished_queue;
    std::vector<Process> process_state(processes, processes + num_processes);
    
    // Initialize remaining time and queues
    for (int i = 0; i < num_processes; i++) {
        process_state[i].remaining_time = process_state[i].burst_time;
        start_queue.push(process_state[i]);
    }

    if (stats_mode) {
        float avg_turnaround = 0;
        float avg_normalized_turnaround = 0;
        int current_time = 0;

        while (current_time < total_time) {
            // Check for new arrivals
            while (!start_queue.empty() && start_queue.front().arrival_time <= current_time) {
                ready_queue.push(start_queue.front());
                start_queue.pop();
            }

            if (!ready_queue.empty()) {
                Process current = ready_queue.front();
                ready_queue.pop();

                int exec_time = std::min(quantum, current.remaining_time);
                current.remaining_time -= exec_time;

                if (current.remaining_time == 0) {
                    current.finish_time = current_time + exec_time;
                    int turnaround = current.finish_time - current.arrival_time;
                    avg_turnaround += turnaround;
                    avg_normalized_turnaround += (float)turnaround / current.burst_time;
                    finished_queue.push(current);
                } else {
                    // Check for any new arrivals during this quantum
                    while (!start_queue.empty() && start_queue.front().arrival_time <= current_time + exec_time) {
                        ready_queue.push(start_queue.front());
                        start_queue.pop();
                    }
                    ready_queue.push(current);
                }
                current_time += exec_time;
            } else {
                current_time++;
            }
        }

        // Update original processes array with results
        int i = 0;
        while (!finished_queue.empty()) {
            Process p = finished_queue.front();
            for (int j = 0; j < num_processes; j++) {
                if (processes[j].name == p.name) {
                    processes[j].finish_time = p.finish_time;
                    break;
                }
            }
            finished_queue.pop();
            i++;
        }

        char policy[10];
        snprintf(policy, sizeof(policy), "RR-%d", quantum);
        print_stats(policy, num_processes, processes);
    } else {
        char timeline[MAX_PROCESSES][MAX_TIME];
        memset(timeline, ' ', sizeof(timeline));
        int current_time = 0;

        while (current_time < total_time) {
            // Check for new arrivals
            while (!start_queue.empty() && start_queue.front().arrival_time <= current_time) {
                ready_queue.push(start_queue.front());
                start_queue.pop();
            }

            if (!ready_queue.empty()) {
                Process current = ready_queue.front();
                ready_queue.pop();

                int exec_time = std::min(quantum, current.remaining_time);
                
                // Mark timeline for executing process
                for (int t = 0; t < exec_time; t++) {
                    for (int i = 0; i < num_processes; i++) {
                        if (process_state[i].arrival_time <= current_time + t) {
                            if (process_state[i].name == current.name) {
                                timeline[i][current_time + t] = '*';
                            } else if (process_state[i].remaining_time > 0) {
                                timeline[i][current_time + t] = '.';
                            }
                        }
                    }
                }

                current.remaining_time -= exec_time;
                
                // Update process state
                for (int i = 0; i < num_processes; i++) {
                    if (process_state[i].name == current.name) {
                        process_state[i].remaining_time = current.remaining_time;
                        break;
                    }
                }

                // Check for new arrivals during execution
                while (!start_queue.empty() && start_queue.front().arrival_time <= current_time + exec_time) {
                    ready_queue.push(start_queue.front());
                    start_queue.pop();
                }

                if (current.remaining_time > 0) {
                    ready_queue.push(current);
                }

                current_time += exec_time;
            } else {
                current_time++;
            }
        }

        char policy[10];
        snprintf(policy, sizeof(policy), "RR-%d", quantum);
        print_timeline(policy, total_time, num_processes, processes, timeline);
    }
}
// 3. SPN (Shortest Process Next) Implementation
void spn(bool stats_mode, int total_time, int num_processes, Process processes[]) {
    std::priority_queue<Process, std::vector<Process>, CompareBurst> ready_queue;
    std::vector<Process> process_state(processes, processes + num_processes);
    std::sort(process_state.begin(), process_state.end(), 
        [](const Process& a, const Process& b) { return a.arrival_time < b.arrival_time; });

    if (stats_mode) {
        int current_time = 0;
        int completed = 0;
        size_t next_arrival = 0;

        while (completed < num_processes) {
            // Add newly arrived processes
            while (next_arrival < process_state.size() && 
                   process_state[next_arrival].arrival_time <= current_time) {
                ready_queue.push(process_state[next_arrival]);
                next_arrival++;
            }

            if (!ready_queue.empty()) {
                Process current = ready_queue.top();
                ready_queue.pop();

                current_time = std::max(current_time, current.arrival_time);
                current_time += current.burst_time;
                completed++;

                for (int i = 0; i < num_processes; i++) {
                    if (processes[i].name == current.name) {
                        processes[i].finish_time = current_time;
                        break;
                    }
                }
            } else if (next_arrival < process_state.size()) {
                current_time = process_state[next_arrival].arrival_time;
            } else {
                current_time++;
            }
        }
        print_stats("SPN", num_processes, processes);
    } else {
        char timeline[MAX_PROCESSES][MAX_TIME];
        memset(timeline, ' ', sizeof(timeline));

        int current_time = 0;
        size_t next_arrival = 0;
        Process* current_process = nullptr;

        while (current_time <= total_time) {
            // Add newly arrived processes to ready queue
            while (next_arrival < process_state.size() && 
                   process_state[next_arrival].arrival_time <= current_time) {
                ready_queue.push(process_state[next_arrival]);
                next_arrival++;
            }

            // Select next process if none is running
            if (current_process == nullptr && !ready_queue.empty()) {
                Process p = ready_queue.top();
                ready_queue.pop();
                current_process = &process_state[p.name - 'A'];
            }

            // Mark timeline
            for (int i = 0; i < num_processes; i++) {
                if (process_state[i].remaining_time > 0 && 
                    process_state[i].arrival_time <= current_time) {
                    if (&process_state[i] == current_process) {
                        timeline[i][current_time] = '*';
                    } else {
                        timeline[i][current_time] = '.';
                    }
                }
            }

            // Execute current process
            if (current_process != nullptr) {
                current_process->remaining_time--;
                if (current_process->remaining_time == 0) {
                    current_process = nullptr;
                }
            }

            current_time++;
        }

        print_timeline("SPN", total_time, num_processes, processes, timeline);
    }

}
void srt(bool stats_mode, int total_time, int num_processes, Process processes[]) {
    int current_time = 0;
    int completed = 0;
    char timeline[MAX_PROCESSES][MAX_TIME];
    memset(timeline, ' ', sizeof(timeline));
    std::vector<int> remaining_times(num_processes);
    std::vector<bool> finished(num_processes, false);

    // Initialize remaining times
    for (int i = 0; i < num_processes; i++) {
        remaining_times[i] = processes[i].burst_time;  // Changed to burst_time
    }

    while (completed < num_processes && current_time <= total_time) {
        int shortest_index = -1;
        int shortest_time = INT_MAX;

        // Find process with shortest remaining time
        for (int i = 0; i < num_processes; i++) {
            if (!finished[i] && processes[i].arrival_time <= current_time && 
                remaining_times[i] < shortest_time) {
                shortest_time = remaining_times[i];
                shortest_index = i;
            }
        }

        if (shortest_index != -1) {
            // Mark running process with *
            timeline[shortest_index][current_time] = '*';
            remaining_times[shortest_index]--;

            // Mark waiting processes with .
            for (int i = 0; i < num_processes; i++) {
                if (i != shortest_index && !finished[i] && 
                    processes[i].arrival_time <= current_time) {
                    timeline[i][current_time] = '.';
                }
            }

            // Check if process completed
            if (remaining_times[shortest_index] == 0) {
                finished[shortest_index] = true;
                processes[shortest_index].finish_time = current_time + 1;
                completed++;
            }
        }
        current_time++;
    }

    if (stats_mode) {
        print_stats("SRT", num_processes, processes);
    } else {
        print_timeline("SRT", total_time, num_processes, processes, timeline);
    }
}

void hrrn(bool stats_mode, int total_time, int num_processes, Process processes[]) {
    std::vector<Process> process_state(processes, processes + num_processes);
    std::sort(process_state.begin(), process_state.end(), 
        [](const Process& a, const Process& b) { return a.arrival_time < b.arrival_time; });

    if (stats_mode) {
        int current_time = 0;
        int completed = 0;
        std::vector<bool> finished(num_processes, false);

        while (completed < num_processes) {
            // Find process with highest response ratio
            double highest_ratio = -1;
            int selected = -1;

            for (int i = 0; i < num_processes; i++) {
                if (!finished[i] && process_state[i].arrival_time <= current_time) {
                    int waiting_time = current_time - process_state[i].arrival_time;
                    double ratio = (waiting_time + process_state[i].burst_time) / 
                                 (double)process_state[i].burst_time;
                    if (ratio > highest_ratio) {
                        highest_ratio = ratio;
                        selected = i;
                    }
                }
            }

            if (selected != -1) {
                current_time += process_state[selected].burst_time;
                finished[selected] = true;
                completed++;
                
                for (int i = 0; i < num_processes; i++) {
                    if (processes[i].name == process_state[selected].name) {
                        processes[i].finish_time = current_time;
                        break;
                    }
                }
            } else {
                current_time++;
            }
        }
        print_stats("HRRN", num_processes, processes);
    } else {
        char timeline[MAX_PROCESSES][MAX_TIME];
        memset(timeline, ' ', sizeof(timeline));
        std::vector<Process> proc_copy = process_state;
        int current_time = 0;
        int current_process = -1;

        while (current_time <= total_time) {
            // Mark ready processes with .
            for (int i = 0; i < num_processes; i++) {
                if (proc_copy[i].remaining_time > 0 && 
                    proc_copy[i].arrival_time <= current_time && 
                    i != current_process) {
                    timeline[i][current_time] = '.';
                }
            }

            // Only select new process if no process is currently running
            if (current_process == -1) {
                double highest_ratio = -1;
                
                for (int i = 0; i < num_processes; i++) {
                    if (proc_copy[i].remaining_time > 0 && proc_copy[i].arrival_time <= current_time) {
                        int waiting_time = current_time - proc_copy[i].arrival_time;
                        double ratio = (waiting_time + proc_copy[i].burst_time) / 
                                     (double)proc_copy[i].burst_time;
                        
                        if (ratio > highest_ratio) {
                            highest_ratio = ratio;
                            current_process = i;
                        }
                    }
                }
            }

            if (current_process != -1) {
                // Override with * for running process
                timeline[current_process][current_time] = '*';
                proc_copy[current_process].remaining_time--;
                
                // If process is finished, allow new process selection
                if (proc_copy[current_process].remaining_time == 0) {
                    current_process = -1;
                }
            }
            current_time++;
        }
        print_timeline("HRRN", total_time, num_processes, processes, timeline);
    }
}

void fb1(bool stats_mode, int total_time, int num_processes, Process processes[]) {
    char timeline[MAX_PROCESSES][MAX_TIME];
    memset(timeline, ' ', sizeof(timeline));
    
    std::vector<std::queue<Process>> feedback_queues(num_processes);
    std::vector<Process> process_state(processes, processes + num_processes);
    int current_process = -1;
    
    // Initialize processes
    for (int i = 0; i < num_processes; i++) {
        process_state[i].remaining_time = process_state[i].burst_time;
        if (process_state[i].arrival_time == 0) {
            process_state[i].current_queue = 0;
            feedback_queues[0].push(process_state[i]);
        }
    }

    if (!stats_mode) {
        int current_time = 0;
        while (current_time <= total_time) {
            // Add newly arrived processes to highest priority queue
            for (int i = 0; i < num_processes; i++) {
                if (process_state[i].arrival_time == current_time && current_time > 0) {
                    process_state[i].current_queue = 0;
                    feedback_queues[0].push(process_state[i]);
                }
            }

            // Check if there are any other processes waiting
            bool other_processes_waiting = false;
            if (current_process != -1) {
                for (int i = 0; i < num_processes; i++) {
                    if (!feedback_queues[i].empty()) {
                        other_processes_waiting = true;
                        break;
                    }
                }
            }

            // If a process ran in the previous time unit and isn't finished,
            // move it to appropriate queue
            if (current_process != -1 && process_state[current_process].remaining_time > 0) {
                int next_queue;
                if (other_processes_waiting) {
                    next_queue = std::min(process_state[current_process].current_queue + 1, num_processes - 1);
                } else {
                    next_queue = process_state[current_process].current_queue;
                }
                process_state[current_process].current_queue = next_queue;
                feedback_queues[next_queue].push(process_state[current_process]);
            }

            // Find highest priority non-empty queue
            current_process = -1;
            for (int i = 0; i < num_processes && current_process == -1; i++) {
                if (!feedback_queues[i].empty()) {
                    Process &p = feedback_queues[i].front();
                    for (int j = 0; j < num_processes; j++) {
                        if (process_state[j].name == p.name) {
                            current_process = j;
                            break;
                        }
                    }
                    feedback_queues[i].pop();
                }
            }

            // Update timeline
            if (current_process != -1) {
                // Mark running process with *
                timeline[current_process][current_time] = '*';
                
                // Mark ready processes with .
                for (int q = 0; q < num_processes; q++) {
                    std::queue<Process> temp = feedback_queues[q];
                    while (!temp.empty()) {
                        Process p = temp.front();
                        temp.pop();
                        for (int i = 0; i < num_processes; i++) {
                            if (processes[i].name == p.name) {
                                timeline[i][current_time] = '.';
                            }
                        }
                    }
                }

                process_state[current_process].remaining_time--;
            }
            
            current_time++;
        }
        print_timeline("FB-1", total_time, num_processes, processes, timeline);
    } else {
        int current_time = 0;
        int completed = 0;
        std::vector<bool> finished(num_processes, false);

        while (completed < num_processes) {
            // Add newly arrived processes
            for (int i = 0; i < num_processes; i++) {
                if (process_state[i].arrival_time == current_time && current_time > 0) {
                    process_state[i].current_queue = 0;
                    feedback_queues[0].push(process_state[i]);
                }
            }

            if (current_process != -1 && process_state[current_process].remaining_time > 0) {
                bool other_processes_waiting = false;
                for (int i = 0; i < num_processes; i++) {
                    if (!feedback_queues[i].empty()) {
                        other_processes_waiting = true;
                        break;
                    }
                }

                int next_queue;
                if (other_processes_waiting) {
                    next_queue = std::min(process_state[current_process].current_queue + 1, num_processes - 1);
                } else {
                    next_queue = process_state[current_process].current_queue;
                }
                process_state[current_process].current_queue = next_queue;
                feedback_queues[next_queue].push(process_state[current_process]);
            }

            current_process = -1;
            for (int i = 0; i < num_processes && current_process == -1; i++) {
                if (!feedback_queues[i].empty()) {
                    Process &p = feedback_queues[i].front();
                    for (int j = 0; j < num_processes; j++) {
                        if (process_state[j].name == p.name) {
                            current_process = j;
                            break;
                        }
                    }
                    feedback_queues[i].pop();
                }
            }

            if (current_process != -1) {
                process_state[current_process].remaining_time--;

                if (process_state[current_process].remaining_time <= 0) {
                    completed++;
                    for (int i = 0; i < num_processes; i++) {
                        if (processes[i].name == process_state[current_process].name && !finished[i]) {
                            processes[i].finish_time = current_time + 1;
                            finished[i] = true;
                            break;
                        }
                    }
                    current_process = -1;
                }
            }
            
            current_time++;
        }
        print_stats("FB-1", num_processes, processes);
    }
}
void fb2i(bool stats_mode, int total_time, int num_processes, Process processes[]) {
    char timeline[MAX_PROCESSES][MAX_TIME];
    memset(timeline, ' ', sizeof(timeline));
    
    std::vector<std::queue<Process>> feedback_queues(num_processes);
    std::vector<Process> process_state(processes, processes + num_processes);
    int current_process = -1;
    int remaining_quantum = 0;
    
    // Initialize processes
    for (int i = 0; i < num_processes; i++) {
        process_state[i].remaining_time = process_state[i].burst_time;
        if (process_state[i].arrival_time == 0) {
            process_state[i].current_queue = 0;
            feedback_queues[0].push(process_state[i]);
        }
    }

    if (!stats_mode) {
        int current_time = 0;
        while (current_time <= total_time) {
            // Add newly arrived processes to highest priority queue
            for (int i = 0; i < num_processes; i++) {
                if (process_state[i].arrival_time == current_time && current_time > 0) {
                    process_state[i].current_queue = 0;
                    feedback_queues[0].push(process_state[i]);
                }
            }

            // Check if quantum expired or no current process
            if (current_process == -1 || remaining_quantum <= 0) {
                // Check if there are any other processes waiting
                bool other_processes_waiting = false;
                if (current_process != -1 && process_state[current_process].remaining_time > 0) {
                    for (int i = 0; i < num_processes; i++) {
                        if (!feedback_queues[i].empty()) {
                            other_processes_waiting = true;
                            break;
                        }
                    }

                    // Move current process to appropriate queue
                    int next_queue;
                    if (other_processes_waiting) {
                        next_queue = std::min(process_state[current_process].current_queue + 1, num_processes - 1);
                    } else {
                        next_queue = process_state[current_process].current_queue;
                    }
                    process_state[current_process].current_queue = next_queue;
                    feedback_queues[next_queue].push(process_state[current_process]);
                }

                // Find highest priority non-empty queue
                current_process = -1;
                for (int i = 0; i < num_processes && current_process == -1; i++) {
                    if (!feedback_queues[i].empty()) {
                        Process &p = feedback_queues[i].front();
                        for (int j = 0; j < num_processes; j++) {
                            if (process_state[j].name == p.name) {
                                current_process = j;
                                remaining_quantum = 1 << i;  // Set quantum to 2^i
                                break;
                            }
                        }
                        feedback_queues[i].pop();
                    }
                }
            }

            // Update timeline
            if (current_process != -1) {
                // Mark running process with *
                timeline[current_process][current_time] = '*';
                
                // Mark ready processes with .
                for (int q = 0; q < num_processes; q++) {
                    std::queue<Process> temp = feedback_queues[q];
                    while (!temp.empty()) {
                        Process p = temp.front();
                        temp.pop();
                        for (int i = 0; i < num_processes; i++) {
                            if (processes[i].name == p.name) {
                                timeline[i][current_time] = '.';
                            }
                        }
                    }
                }

                process_state[current_process].remaining_time--;
                remaining_quantum--;

                // If process finished
                if (process_state[current_process].remaining_time <= 0) {
                    current_process = -1;
                }
            }
            
            current_time++;
        }
        print_timeline("FB-2i", total_time, num_processes, processes, timeline);
    } else {
        int current_time = 0;
        int completed = 0;
        std::vector<bool> finished(num_processes, false);

        while (completed < num_processes) {
            // Add newly arrived processes
            for (int i = 0; i < num_processes; i++) {
                if (process_state[i].arrival_time == current_time && current_time > 0) {
                    process_state[i].current_queue = 0;
                    feedback_queues[0].push(process_state[i]);
                }
            }

            // Check if quantum expired or no current process
            if (current_process == -1 || remaining_quantum <= 0) {
                if (current_process != -1 && process_state[current_process].remaining_time > 0) {
                    bool other_processes_waiting = false;
                    for (int i = 0; i < num_processes; i++) {
                        if (!feedback_queues[i].empty()) {
                            other_processes_waiting = true;
                            break;
                        }
                    }

                    int next_queue;
                    if (other_processes_waiting) {
                        next_queue = std::min(process_state[current_process].current_queue + 1, num_processes - 1);
                    } else {
                        next_queue = process_state[current_process].current_queue;
                    }
                    process_state[current_process].current_queue = next_queue;
                    feedback_queues[next_queue].push(process_state[current_process]);
                }

                current_process = -1;
                for (int i = 0; i < num_processes && current_process == -1; i++) {
                    if (!feedback_queues[i].empty()) {
                        Process &p = feedback_queues[i].front();
                        for (int j = 0; j < num_processes; j++) {
                            if (process_state[j].name == p.name) {
                                current_process = j;
                                remaining_quantum = 1 << i;  // Set quantum to 2^i
                                break;
                            }
                        }
                        feedback_queues[i].pop();
                    }
                }
            }

            if (current_process != -1) {
                process_state[current_process].remaining_time--;
                remaining_quantum--;

                if (process_state[current_process].remaining_time <= 0) {
                    completed++;
                    for (int i = 0; i < num_processes; i++) {
                        if (processes[i].name == process_state[current_process].name && !finished[i]) {
                            processes[i].finish_time = current_time + 1;
                            finished[i] = true;
                            break;
                        }
                    }
                    current_process = -1;
                }
            }
            
            current_time++;
        }
        print_stats("FB-2i", num_processes, processes);
    }
}

void aging(bool stats_mode, int quantum, int total_time, int num_processes, Process processes[]) {
    std::queue<Process*> ready_queue;
    std::vector<Process> process_state(processes, processes + num_processes);
    size_t index = 0;
    int current_time = 0;
    Process* last_process = nullptr;

    // Initialize process priorities
    for (auto& process : process_state) {
        process.priority = process.burst_time;
        process.waiting_time = 21;
        process.finish_time = 21;
    }

    if (!stats_mode) {
        char timeline[MAX_PROCESSES][MAX_TIME];
        memset(timeline, ' ', sizeof(timeline));

        while (current_time < total_time) {
            // Add newly arrived processes to ready queue
            while (index < process_state.size() && process_state[index].arrival_time <= current_time) {
                ready_queue.push(&process_state[index]);
                process_state[index].lastexist = current_time;
                process_state[index].priority++;
                index++;
            }

            if (!ready_queue.empty()) {
                // Sort ready queue by priority
                std::vector<Process*> temp_queue;
                while (!ready_queue.empty()) {
                    temp_queue.push_back(ready_queue.front());
                    ready_queue.pop();
                }
                
                std::sort(temp_queue.begin(), temp_queue.end(),
                    [](Process* a, Process* b) { return a->priority > b->priority; });

                Process* current_process = temp_queue[0];
                temp_queue.erase(temp_queue.begin());

                // Check if same process as last time
                if (last_process != nullptr && last_process->name == current_process->name) {
                    last_process->waiting_time = INT_MAX;
                }

                // Execute for quantum duration
                for (int i = 0; i < quantum && current_time < total_time; i++) {
                    // Mark timeline
                    for (size_t j = 0; j < process_state.size(); j++) {
                        if (process_state[j].arrival_time <= current_time) {
                            if (&process_state[j] == current_process) {
                                timeline[j][current_time] = '*';
                                current_process->priority = current_process->burst_time;
                                current_process->lastexist = INT_MAX;
                            } else {
                                timeline[j][current_time] = '.';
                                // Age waiting processes
                                for (auto& waiting_proc : temp_queue) {
                                    if (waiting_proc->name == process_state[j].name) {
                                        waiting_proc->priority++;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    current_time++;
                }

                // Put remaining processes back in ready queue
                for (auto proc : temp_queue) {
                    ready_queue.push(proc);
                }
                ready_queue.push(current_process);
                last_process = current_process;
                current_process->lastexist = current_time;
            } else {
                current_time++;
            }
        }

        print_timeline("Aging", total_time, num_processes, processes, timeline);
    } else {
        print_stats("Aging", num_processes, processes);
    }
}
int main() {
    std::string mode;
    std::getline(std::cin, mode);
    mode.erase(std::remove(mode.begin(), mode.end(), '\r'), mode.end());

    std::string policies_line;
    std::getline(std::cin, policies_line);
    policies_line.erase(std::remove(policies_line.begin(), policies_line.end(), '\r'), policies_line.end());

    std::string time_str;
    std::getline(std::cin, time_str);
    int total_time = std::stoi(time_str);

    std::string proc_str;
    std::getline(std::cin, proc_str);
    int num_processes = std::stoi(proc_str);

    Process processes[MAX_PROCESSES];
    for (int i = 0; i < num_processes; i++) {
        std::string line;
        std::getline(std::cin, line);
        line.erase(std::remove_if(line.begin(), line.end(), 
            [](unsigned char c) { return std::isspace(c); }), line.end());
        
        size_t pos1 = line.find(',');
        size_t pos2 = line.find(',', pos1 + 1);
        
        processes[i].name = line[0];
        processes[i].arrival_time = std::stoi(line.substr(pos1 + 1, pos2 - pos1 - 1));
        processes[i].burst_time = std::stoi(line.substr(pos2 + 1));
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].priority = processes[i].burst_time; // For aging
    }

    bool stats_mode = (mode == "stats");
    std::vector<std::string> policies;
    std::stringstream ss(policies_line);
    std::string policy;
    
    while (std::getline(ss, policy, ',')) {
        policies.push_back(policy);
    }

    for (const auto& p : policies) {
        std::vector<Process> proc_copy(processes, processes + num_processes);
        
        if (p == "1") {
            fcfs(stats_mode, total_time, num_processes, processes);
        }
        else if (p.substr(0, 2) == "2-") {
            int quantum = std::stoi(p.substr(2));
            round_robin(stats_mode, quantum, total_time, num_processes, processes);
        }
        else if (p == "3") {
            spn(stats_mode, total_time, num_processes, processes);
        }
        else if (p == "4") {
            srt(stats_mode, total_time, num_processes, processes);
        }
        else if (p == "5") {
            hrrn(stats_mode, total_time, num_processes, processes);
        }
        else if (p == "6") {
            fb1(stats_mode, total_time, num_processes, processes);
        }
        else if (p == "7") {
            fb2i(stats_mode, total_time, num_processes, processes);
        }
        else if (p.substr(0, 2) == "8-") {
            int quantum = std::stoi(p.substr(2));
            aging(stats_mode, quantum, total_time, num_processes, processes);
        }

        // Restore processes state for next algorithm
        std::copy(proc_copy.begin(), proc_copy.end(), processes);
    }

    return 0;
}
