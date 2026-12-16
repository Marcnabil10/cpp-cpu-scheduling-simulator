#include "common.h"

// Round Robin: dispatch FIFO with a fixed positive quantum (time units per turn).
// Parameters: processes holds the input records and receives remaining/finish updates;
// lastInstant is the trace length, and trace receives one row per input process.
// The simulation runs until completion, even beyond the displayed timeline.
void RR(vector<Process>& processes,int lastInstant,int quantum,vector<string>& trace) 
{
    int n=processes.size();
    trace.assign(n,string(lastInstant,' '));
    // Ready FIFO stores process indices. The running process is kept outside it.
    queue<int> ready;
    // A value of -1 means the CPU has no running process.
    int current=-1;
    // Time consumed in the current turn, reset whenever a process is dispatched.
    int used=0;
    int completed=0;

    // Simulate the interval [t, t+1) on each iteration.
    for (int t=0;completed<n;t++) {
        // Enqueue arrivals at t in input order, ahead of any process requeued at t.
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival == t) {
                ready.push(i);
            }
        }

        // An unfinished process whose quantum expired goes to the FIFO tail.
        if (current != -1 && used==quantum) {
            ready.push(current);
            current= -1;
        }
        // Choose the oldest ready entry; FIFO resolves all queue ties.
        if (current == -1 && !ready.empty()) {
            current = ready.front();
            ready.pop();
            used = 0;
        }

        // Only record visible slots. Mark arrived, unfinished processes as running or waiting.
        if (t<lastInstant) {
            for (int i=0;i<n;i++) {
                if (processes[i].arrival <= t && processes[i].remaining > 0) {
                    if (i==current)
                        trace[i][t] = '*';
                    else
                        trace[i][t] = '.';
                }
            }
        }

        if (current != -1) {
            // Execute one unit; an idle CPU does not consume any service.
            processes[current].remaining--;
            used++;
            // Completion takes precedence over requeueing, even at an exact quantum boundary.
            if (processes[current].remaining == 0) {
                processes[current].finish = t+1;
                completed++;
                current = -1;
            }
        }
    }
}