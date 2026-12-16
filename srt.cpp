#include "common.h"

// Shortest Remaining Time (preemptive): choose the least remaining service each tick.
// Parameters: processes holds the input records and receives remaining/finish updates;
// lastInstant is the trace length, and trace receives one row per input process.
// The simulation runs until completion, even beyond the displayed timeline.
void SRT(vector<Process>& processes,int lastInstant,vector<string>& trace) {
    int n = processes.size();
    // Allocate the trace without changing the input row order.
    trace.assign(n,string(lastInstant,' '));
    int completed = 0;

    for (int t=0;completed<n;t++) {
        // Reconsider all ready processes every tick, including newly arrived ones.
        // There is no FIFO requeue step; an unfinished process remains eligible.
        int current = -1;
        for (int i=0;i<n;i++) {
            if (processes[i].arrival <= t && processes[i].remaining > 0) {
                // Compare remaining time, then arrival time; if both tie, retain input order.
                // A newly arrived process can replace the previous one if it ranks first.
                if (current == -1 ||processes[i].remaining < processes[current].remaining ||
                    (processes[i].remaining == processes[current].remaining &&
                     processes[i].arrival < processes[current].arrival)) {

                    current = i;
                }
            }
        }

        // Mark running and waiting states only inside the visible timeline.
        if (t<lastInstant) {
            for (int i=0;i<n;i++) {
                if (processes[i].arrival <= t &&processes[i].remaining > 0) {
                    if (i==current)
                        trace[i][t] = '*';
                    else
                        trace[i][t] = '.';
                }
            }
        }

        if (current != -1) {
            // Execute a single time unit before the next scheduling decision.
            processes[current].remaining--;
            // Save the end of this interval as the finish time; completed jobs are ineligible.
            if (processes[current].remaining == 0) {
                processes[current].finish=t+1;
                completed++;
            }
        }
    }
}