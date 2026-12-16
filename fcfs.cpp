#include "common.h"

// First Come First Serve (non-preemptive): run processes in arrival order.
// Parameters: processes holds the input records and receives remaining/finish updates;
// lastInstant is the trace length, and trace receives one row per input process.
// The simulation runs until completion, even beyond the displayed timeline.
void FCFS(vector<Process>& processes,int lastInstant,vector<string>& trace) 
{

    int n = processes.size();
    // Time at which the CPU becomes available for the next process.
    int currentTime = 0;

    // Start with blank cells: not yet arrived, finished, or otherwise inactive.
    trace.assign(n,string(lastInstant,' '));

    // Sort indices rather than the records so output rows stay in input order.
    vector<int> order;

    for (int i = 0; i < n; i++) {
        order.push_back(i);
    }

    // Earlier arrivals come first; stable_sort keeps input order for equal arrivals.
    stable_sort(order.begin(), order.end(),[&](int a, int b)
    
        {
            return processes[a].arrival < processes[b].arrival;
        });

    for (int i : order) {

        // If the CPU is idle, jump to the arrival; otherwise wait for the previous finish.
        int start = max(currentTime, processes[i].arrival);
        int finish = start + processes[i].service;

        // Record waiting slots from arrival up to (but not including) dispatch.
        for (int t = processes[i].arrival;t < start && t < lastInstant; t++) {
            trace[i][t] = '.';
        }

        // Record uninterrupted execution, clipped to the displayed timeline.
        for (int t = start;t < finish && t < lastInstant; t++) {
            trace[i][t] = '*';
        }
        // The process is complete; store its actual finish even beyond lastInstant.
        processes[i].finish = finish;
        processes[i].remaining = 0;
        currentTime = finish;
    }
}