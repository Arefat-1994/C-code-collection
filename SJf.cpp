#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

// Structure to represent a process
struct Process {
    int pid;            // Process ID
    int arrival_time;   // Arrival time
    int burst_time;     // Burst time
    int start_time;     // Start time
    int finish_time;    // Completion time (CT)
    int waiting_time;   // Waiting time (WT)
    int turnaround_time;// Turnaround time (TAT)
    int response_time;  // Response time (RT)
};

// Function to compare processes based on arrival time
bool compareArrivalTime(Process a, Process b) {
    return a.arrival_time < b.arrival_time;
}

// Function to compare processes based on burst time
bool compareBurstTime(Process a, Process b) {
    return a.burst_time < b.burst_time;
}

// Function to perform Non-Preemptive SJF scheduling
void nonPreemptiveSJF(vector<Process>& processes) {
    // Sort processes by arrival time
    sort(processes.begin(), processes.end(), compareArrivalTime);

    int current_time = 0;
    vector<Process> completed_processes;
    vector<pair<string, int>> gantt_chart;  // Stores process ID and start time

    double total_TAT = 0, total_WT = 0, total_RT = 0;

    while (!processes.empty()) {
        // Find processes that have arrived by the current time
        vector<Process> ready_processes;
        for (auto& p : processes) {
            if (p.arrival_time <= current_time) {
                ready_processes.push_back(p);
            }
        }

        if (ready_processes.empty()) {
            // If no processes are ready, the CPU is idle
            gantt_chart.push_back({"Idle", current_time});
            current_time = processes[0].arrival_time;
            continue;
        }

        // Sort ready processes by burst time (SJF)
        sort(ready_processes.begin(), ready_processes.end(), compareBurstTime);

        // Select the process with the shortest burst time
        Process shortest_process = ready_processes[0];

        // Set start time and finish time
        shortest_process.start_time = current_time;
        shortest_process.finish_time = current_time + shortest_process.burst_time;

        // Calculate waiting time, turnaround time, and response time
        shortest_process.waiting_time = shortest_process.start_time - shortest_process.arrival_time;
        shortest_process.turnaround_time = shortest_process.finish_time - shortest_process.arrival_time;
        shortest_process.response_time = shortest_process.start_time - shortest_process.arrival_time;

        // Update Gantt chart
        gantt_chart.push_back({"P" + to_string(shortest_process.pid), shortest_process.start_time});

        // Update total times for averages
        total_TAT += shortest_process.turnaround_time;
        total_WT += shortest_process.waiting_time;
        total_RT += shortest_process.response_time;

        // Update current time
        current_time = shortest_process.finish_time;

        // Remove the completed process from the list
        for (auto it = processes.begin(); it != processes.end(); ++it) {
            if (it->pid == shortest_process.pid) {
                processes.erase(it);
                break;
            }
        }

        // Add the completed process to the list of completed processes
        completed_processes.push_back(shortest_process);
    }

    // Print Process Information
    cout << "\nProcess Scheduling Details:\n";
    cout << "-----------------------------------------------------------------------------------------\n";
    cout << "P   | AT  | BT  | ST  | CT  | TAT | WT  | RT  \n";
    cout << "-----------------------------------------------------------------------------------------\n";
    for (auto& p : completed_processes) {
        cout << setw(3) << p.pid << " | "
             << setw(3) << p.arrival_time << " | "
             << setw(3) << p.burst_time << " | "
             << setw(3) << p.start_time << " | "
             << setw(3) << p.finish_time << " | "
             << setw(3) << p.turnaround_time << " | "
             << setw(3) << p.waiting_time << " | "
             << setw(3) << p.response_time << " \n";
    }
    cout << "-----------------------------------------------------------------------------------------\n";

    // Print Averages
    int n = completed_processes.size();
    cout << fixed << setprecision(2);
    cout << "Average Turnaround Time (TAT): " << total_TAT / n << "\n";
    cout << "Average Waiting Time (WT): " << total_WT / n << "\n";
    cout << "Average Response Time (RT): " << total_RT / n << "\n";

    // Print Gantt Chart
    cout << "\nGantt Chart:\n";
    cout << "--------------------------------------------------------------------------------\n";
    for (auto& entry : gantt_chart) {
        cout << "  " << entry.first << "  ";
    }
    cout << "\n--------------------------------------------------------------------------------\n";
    for (auto& entry : gantt_chart) {
        cout << setw(4) << entry.second << "   ";
    }
    cout << setw(4) << current_time << "\n";
    cout << "--------------------------------------------------------------------------------\n";
}

int main() {
    int n;
    cout << "Enter the number of processes: ";
    cin >> n;

    vector<Process> processes;
    for (int i = 0; i < n; i++) {
        Process p;
        p.pid = i + 1;
        cout << "Enter arrival time for process " << p.pid << ": ";
        cin >> p.arrival_time;
        cout << "Enter burst time for process " << p.pid << ": ";
        cin >> p.burst_time;
        processes.push_back(p);
    }

    nonPreemptiveSJF(processes);

    return 0;
}