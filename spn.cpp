
#include "common.h"

// Shortest Process Next (non-preemptive): choose the smallest original service time.
// Parameters: processes holds the input records and receives remaining/finish updates;
// lastInstant is the trace length, and trace receives one row per input process.
// The simulation runs until completion, even beyond the displayed timeline.
void SPN(vector<Process>& processes, int lastInstant, vector<string>& trace)
{
    int n = processes.size();
    int currentTime = 0;
    int completed = 0;

    // Blank trace cells represent inactive processes.
    trace.assign(n, string(lastInstant, ' '));

    for (int i = 0; i < n; i++) {
        // Reset service remaining and finish time before this simulation.
        processes[i].remaining = processes[i].service;
        processes[i].finish = 0;
    }

    while (completed < n) {

        // Search only at a dispatch boundary; a running process is never preempted.
        int nextProcess = -1;

        for (int i = 0; i < n; i++) {
            if (processes[i].arrival <= currentTime &&
                processes[i].remaining > 0) {

                // Prefer smaller service time, then earlier arrival. If both match,
                // keep the first process encountered (input order).
                if (nextProcess == -1 ||
                    processes[i].service < processes[nextProcess].service ||
                    (processes[i].service == processes[nextProcess].service &&
                     processes[i].arrival < processes[nextProcess].arrival)) {
                    nextProcess = i;
                }
            }
        }

        // No process is ready: leave the CPU idle for one time unit.
        if (nextProcess == -1) {
            currentTime++;
            continue;
        }

        // Run the selected process through completion before choosing again.
        int start = currentTime;
        int finish = start + processes[nextProcess].remaining;

        while (currentTime < finish) {

            // Include new arrivals as waiting during the run; clip only the trace, not the simulation.
            if (currentTime < lastInstant) {
                for (int i = 0; i < n; i++) {
                    if (processes[i].arrival <= currentTime &&
                        processes[i].remaining > 0) {
                        trace[i][currentTime] = '.';
                    }
                }

                trace[nextProcess][currentTime] = '*';
            }

            // Consume one service unit and advance the clock.
            processes[nextProcess].remaining--;
            currentTime++;
        }

        // Store the true completion time for statistics.
        if (processes[nextProcess].remaining == 0) {
            processes[nextProcess].finish = currentTime;
            completed++;
        }
    }
}
