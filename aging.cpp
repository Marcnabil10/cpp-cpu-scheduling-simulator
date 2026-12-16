#include "common.h"

// Priority aging: at each dispatch, reset the previous runner's priority,
// increment every other arrived process, and select the highest priority.
// Parameters: processes holds arrival and initial priority, quantum is the positive
// turn length, lastInstant is the simulation horizon, and trace receives the timeline.
// Updates priority and uses remaining to store initial priority; finish stays zero.
// Unlike the other policies, no service duration is supplied and no job completes.
void Aging(vector<Process>& processes, int quantum, int lastInstant, vector<string>& trace)
{
    int n = processes.size();
    int currentTime = 0;

    trace.assign(n, string(lastInstant, ' '));

    // Tie-break key represents FIFO age among equal-priority eligible processes.
    // Smaller keys are older; even keys represent arrival, odd keys represent requeue.
    vector<int> queueKey(n);

    for (int i = 0; i < n; i++) {
        // Preserve the original priority separately so it can be restored after each turn.
        processes[i].remaining = processes[i].priority;
        processes[i].finish = 0;
        // Encode arrival t as 2*t. Equal arrivals have equal keys and keep input order.
        queueKey[i] = processes[i].arrival * 2;
    }

    int currentProcess = -1;

    // Stop at the requested horizon; Aging has no completion-based stopping condition.
    while (currentTime < lastInstant) {

        // Reset the previous runner to its initial priority before the next selection.
        if (currentProcess != -1) {
            processes[currentProcess].priority = processes[currentProcess].remaining;
        }

        for (int i = 0; i < n; i++) {
            // Age all other arrived processes once per scheduling decision, including new arrivals.
            if (processes[i].arrival <= currentTime && i != currentProcess) {
                processes[i].priority++;
            }
        }

        // Scan eligible processes to find the highest priority. Equal priorities use
        // the smaller queueKey, then input order when keys also match.
        int nextProcess = -1;
        int highestPriority = -1;

        for (int i = 0; i < n; i++) {
            if (processes[i].arrival <= currentTime) {

                if (nextProcess == -1 || processes[i].priority > highestPriority ||
                    (processes[i].priority == highestPriority && queueKey[i] < queueKey[nextProcess])) {

                    nextProcess = i;
                    highestPriority = processes[i].priority;
                }
            }
        }

        // If nothing has arrived, advance one idle unit and try again.
        if (nextProcess == -1) {
            currentProcess = -1;
            currentTime++;
            continue;
        }

        currentProcess = nextProcess;

        // Run a full quantum unless the display horizon cuts the turn short.
        // Arrivals within the quantum wait until the next dispatch.
        int endTime = min(currentTime + quantum, lastInstant);

        while (currentTime < endTime) {

            for (int i = 0; i < n; i++) {
                if (processes[i].arrival <= currentTime) {
                    trace[i][currentTime] = '.';
                }
            }

            // The chosen process runs; all other arrived processes remain waiting.
            trace[currentProcess][currentTime] = '*';

            currentTime++;
        }

        // Encode requeue at time t as 2*t+1, after new arrivals at t (2*t).
        // This gives equal-priority jobs round-robin order without a physical FIFO.
        queueKey[currentProcess] = currentTime * 2 + 1;
    }
}