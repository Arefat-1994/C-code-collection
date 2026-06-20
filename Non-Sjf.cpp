#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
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

// Structure to represent a segment in the Gantt chart
struct GanttSegment {
    string label;  // "P1", "P2", or "Idle"
    int start;     // Start time of the segment
    int finish;    // Finish time of the segment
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
    vector<GanttSegment> gantt_chart;  // Stores each segment info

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
            // CPU is idle if no process has arrived
            int idle_start = current_time;
            current_time = processes[0].arrival_time;
            gantt_chart.push_back({"Idle", idle_start, current_time});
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

        // Update Gantt chart with this process segment
        gantt_chart.push_back({"P" + to_string(shortest_process.pid), current_time, shortest_process.finish_time});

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
    cout << "---------------------------------------------------------------------\n";

    // Print the process blocks
    for (auto& seg : gantt_chart) {
        int blockWidth = seg.finish - seg.start;
        // Adjust block width display based on burst time for visual spacing
        cout << "| " << seg.label << " ";
        for (int i = 0; i < blockWidth; i++) cout << "-";
    }
    cout << "|\n";

    // Print the time markers below the blocks
    for (auto& seg : gantt_chart) {
        cout << seg.start;
        int blockWidth = seg.finish - seg.start;
        for (int i = 0; i < blockWidth + 3 - to_string(seg.start).length(); i++)
            cout << " ";
    }
    cout << current_time << "\n";

    // Also list each segment's interval details
    cout << "\nDetailed Gantt Intervals:\n";
    for (auto& seg : gantt_chart) {
        cout << seg.label << " : From " << seg.start << " to " << seg.finish << "\n";
    }
    cout << "---------------------------------------------------------------------\n";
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