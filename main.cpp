#include "common.h"
#include <sstream>

// Read the lab input from stdin, run each requested policy independently,
// and write the requested result to stdout. No parameters; returns 0 on completion.
int main() {

    string mode;
    string policies;
    int lastInstant;
    int n;

    // Read output mode, comma-separated policies, trace horizon and process count.
    cin >> mode;
    cin >> policies;
    cin >> lastInstant;
    cin >> n;

    // Parallel arrays: each policy ID has a matching quantum at the same index.
    vector<int> algorithms;
    vector<int> quantums;

    stringstream ss(policies);
    string policy;

    // Split the policy list on commas; a dash separates the policy ID and quantum.
    while (getline(ss, policy, ',')) {

        int pos = policy.find('-');

        // Policies without a quantum store 0 as a placeholder.
        if (pos == -1) {
            algorithms.push_back(stoi(policy));
            quantums.push_back(0);
        }
        else {
            algorithms.push_back(stoi(policy.substr(0, pos)));
            quantums.push_back(stoi(policy.substr(pos + 1)));
        }
    }

    // Preserve the input ordering for output rows and final tie breaks.
    vector<Process> processes(n);

    for (int i = 0; i < n; i++) {

        char comma;
        int value;

        // Consume the commas between name, arrival and the third numeric field.
        cin >> processes[i].name
            >> comma
            >> processes[i].arrival
            >> comma
            >> value;

        // The third field is service for policies 1-7, initial priority for Aging.
        // Initialize both representations; the chosen policy uses the relevant one.
        processes[i].service = value;
        processes[i].remaining = value;
        processes[i].priority = value;
        processes[i].finish = 0;
    }

    // Process requested policies in exactly the input order (including repeated IDs).
    for (int i = 0; i < algorithms.size(); i++) {

        // Give each policy a fresh copy so remaining, finish and priority changes
        // from one run cannot affect another run.
        vector<Process> p = processes;
        vector<string> trace;
        string name;

        // Dispatch by numeric policy ID and assign the exact output label.
        switch (algorithms[i]) {

            case 1:
                name = "FCFS";
                FCFS(p, lastInstant, trace);
                break;

            case 2:
                name = "RR-" + to_string(quantums[i]);
                RR(p, lastInstant, quantums[i], trace);
                break;

            case 3:
                name = "SPN";
                SPN(p, lastInstant, trace);
                break;

            case 4:
                name = "SRT";
                SRT(p, lastInstant, trace);
                break;

            case 5:
                name = "HRRN";
                HRRN(p, lastInstant, trace);
                break;

            case 6:
                name = "FB-1";
                FB1(p, lastInstant, trace);
                break;

            case 7:
                name = "FB-2i";
                FB2i(p, lastInstant, trace);
                break;

            // Aging takes quantum before lastInstant in its existing function signature.
            case 8:
                name = "Aging";
                Aging(p, quantums[i], lastInstant, trace);
                break;

            default:
                continue;
        }

        // Print the requested output
        // Output functions only read the results; they do not run the scheduler.
        if (mode == "trace")
            printTrace(name, p, lastInstant, trace);

        else if (mode == "stats")
            printStats(name, p);
    }
    return 0;
}