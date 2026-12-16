#include "common.h"

// Feedback scheduling with quantum 1 at every priority level.
// Parameters: processes holds the input records and receives remaining/finish updates;
// lastInstant is the trace length, and trace receives one row per input process.
// The simulation runs until completion, even beyond the displayed timeline.
void FB1(vector<Process>& processes,int lastInstant,vector<string>& trace) {

    int n = processes.size();
    trace.assign(n,string(lastInstant,' '));
    // Q0 has highest priority. Each level is a FIFO of process indices;
    // create lower-priority levels dynamically as they are needed.
    vector<queue<int>> queues(1);
    // level[i] records the queue of process i, including while it is running.
    // All processes initially belong to level 0.
    vector<int> level(n,0);

    // Keep the previously running unfinished process outside the queues until next tick.
    int current = -1;
    int completed=0;

    for (int t=0;completed<n;t++) {
        for (int i=0;i<n;i++) {
            // New arrivals enter Q0 in input order, before the expired process is requeued.
            if (processes[i].arrival == t) {
                queues[0].push(i);
            }
        }

        // Check all levels after admitting arrivals, but before requeueing current.
        bool othersWaiting=false;
        for (int q=0;q<queues.size();q++) {
            if (!queues[q].empty()) {
                othersWaiting =true;
                break;
            }
        }

        if (current != -1) {
            // Demote by one level only if another process is ready; otherwise retain the level.
            if (othersWaiting) {
                level[current]++;
            }
            // Allocate the next lower queue if it does not yet exist.
            if (level[current] == queues.size()) {
                queues.push_back(queue<int>());
            }
            // Append to the target FIFO; existing entries at that level stay ahead.
            queues[level[current]].push(current);
            current = -1;
        }

        for (int q=0;q<queues.size();q++) {
            if (!queues[q].empty()) {
                // Scanning levels from zero chooses highest priority, then FIFO within that level.
                current = queues[q].front();
                queues[q].pop();
                break;
            }
        }

        // Write the trace for arrived, unfinished processes without exceeding its length.
        if (t<lastInstant) {
            for (int i=0;i<n;i++) {
                if (processes[i].arrival <= t && processes[i].remaining >0) {
                    if (i == current)
                        trace[i][t] = '*';
                    else
                        trace[i][t] = '.';
                }
            }
        }

        if (current != -1) {
            // Every turn is exactly one time unit at every queue level.
            processes[current].remaining--;
            // A completed process is not requeued at the next boundary.
            if (processes[current].remaining == 0) {
                processes[current].finish = t+1;
                completed++;
                current = -1;
            }
        }
    }
}