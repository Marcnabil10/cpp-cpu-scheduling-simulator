#include "common.h"

// Highest Response Ratio Next (non-preemptive): select the largest (wait + service)/service.
// Parameters: processes holds the input records and receives remaining/finish updates;
// lastInstant is the trace length, and trace receives one row per input process.
// The simulation runs until completion, even beyond the displayed timeline.
void HRRN(vector<Process>& processes,int lastInstant,vector<string>& trace) {

    int n = processes.size();
    trace.assign(n,string(lastInstant,' '));
    // Keep the running process across ticks until it finishes.
    int current = -1;
    int completed = 0;

    for (int t=0;completed<n;t++) {
        // Choose only when the CPU is idle. Arrivals during a run must wait.
        if (current == -1) {
            double highestRatio = -1;
            for (int i=0;i<n;i++) {
                if (processes[i].arrival <= t && processes[i].remaining > 0) {
                    // Since a ready candidate has not started, waiting time is current time minus arrival.
                    int waiting = t-processes[i].arrival;
                    // Use floating-point division to preserve fractional response ratios.
                    double ratio =1.0+(double)waiting / processes[i].service;
                    // A strict comparison retains the first candidate in input order on an equal ratio.
                    if (ratio > highestRatio) {
                        highestRatio=ratio;
                        current=i;
                    }
                }
            }
        }
        
        // Record the selected process and all other arrived, unfinished processes.
        if (t<lastInstant) {
            for (int i=0;i<n;i++) {
                if (processes[i].arrival <= t && processes[i].remaining > 0) {
                    if (i == current)
                        trace[i][t] = '*';
                    else
                        trace[i][t] = '.';
                }
            }
        }

        if (current != -1) {
            // Run the current process for one unit without reconsidering the choice.
            processes[current].remaining--;
            // Release the CPU only at completion; the next tick admits and compares ready jobs.
            if (processes[current].remaining == 0) {
                processes[current].finish=t+1;
                completed++;
                current = -1;
            }
        }
    }
}