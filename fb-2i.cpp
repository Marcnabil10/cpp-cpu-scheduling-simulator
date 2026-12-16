#include "common.h"

// Feedback scheduling with quantum 2^i at queue level i (Q0 is highest).
// Parameters: processes holds the input records and receives remaining/finish updates;
// lastInstant is the trace length, and trace receives one row per input process.
// The simulation runs until completion, even beyond the displayed timeline.
void FB2i(vector<Process>& processes, int lastInstant, vector<string>& trace)
{
    int n = processes.size();
    int currentTime = 0;
    int completed = 0;

    trace.assign(n, string(lastInstant, ' '));

    // Store FIFO queues in priority order; allocate lower levels on demand.
    vector<queue<int>> queues(1);

    for (int i = 0; i < n; i++) {
        // Reset remaining service and finish time for this simulation.
        processes[i].remaining = processes[i].service;
        processes[i].finish = 0;
    }

    // The currently dispatched process, or -1 if the CPU is free.
    int nextProcess = -1;
    // Remember its original queue level for the next demotion decision.
    int queueIndex = -1;
    // Number of execution units still available in the current turn.
    int quantumLeft = 0;
    // An unfinished process with an expired quantum is held until the next tick.
    // This allows arrivals at that exact boundary to enter Q0 before it is requeued.
    int pendingProcess = -1;
    // The expired process's former level, used to calculate its destination.
    int pendingQueue = -1;

    while (completed < n) {

        for (int i = 0; i < n; i++) {
            // Admit simultaneous arrivals in input order before processing pendingProcess.
            if (processes[i].arrival == currentTime) {
                queues[0].push(i);
            }

            // Initially mark every visible, arrived, unfinished process as waiting.
            if (currentTime < lastInstant && processes[i].arrival <= currentTime && processes[i].remaining > 0) {
                trace[i][currentTime] = '.';
            }
        }

        // Resolve the expired turn after arrivals have been added, not at the previous tick.
        if (pendingProcess != -1) {
            bool anyWaiting = false;
            for (int i = 0; i < queues.size(); i++) {
                if (!queues[i].empty()) anyWaiting = true;
            }
            // Demote one level if any other process is ready; otherwise keep the same level.
            int target = anyWaiting ? pendingQueue + 1 : pendingQueue;
            if (target >= queues.size()) {
                queues.push_back(queue<int>());
            }
            // Append to the destination FIFO, behind its existing entries.
            queues[target].push(pendingProcess);
            pendingProcess = -1;
            pendingQueue = -1;
        }

        // Dispatch only when the CPU is free; a higher-priority arrival does not
        // interrupt an active quantum.
        if (nextProcess == -1) {
            for (int i = 0; i < queues.size(); i++) {
                if (!queues[i].empty()) {
                    // Scan from Q0; within a level choose the FIFO head.
                    queueIndex = i;
                    nextProcess = queues[i].front();
                    queues[i].pop();

                    // A left shift computes 2^i (1, 2, 4, 8, ...).
                    quantumLeft = 1 << i;
                    break;
                }
            }
        }

        if (nextProcess == -1) {
            currentTime++;
            continue;
        }

        if (currentTime < lastInstant) {
            // Overwrite the waiting mark for the running process with a running mark.
            trace[nextProcess][currentTime] = '*';
        }

        // Execute one unit, consume one quantum unit and advance the clock.
        processes[nextProcess].remaining--;
        quantumLeft--;
        currentTime++;

        // Finish takes priority over an expired quantum, so completed jobs never requeue.
        if (processes[nextProcess].remaining == 0) {
            processes[nextProcess].finish = currentTime;
            completed++;
            nextProcess = -1;
            queueIndex = -1;
            quantumLeft = 0;
        // If unfinished and the turn expired, defer requeueing until next tick
        // so new arrivals are considered before deciding whether to demote.
        } else if (quantumLeft == 0) {
            pendingProcess = nextProcess;
            pendingQueue = queueIndex;
            nextProcess = -1;
            queueIndex = -1;
        }
    }
}