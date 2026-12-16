#include "common.h"
#include <iomanip>

// Print the scheduling timeline to stdout using the lab's exact spacing.
// name is the policy label, processes supplies row names in input order,
// lastInstant is the displayed horizon and trace holds the recorded states.
// Does not modify the process records or the trace.
void printTrace(const string& name,
                const vector<Process>& processes,
                int lastInstant,
                const vector<string>& trace) {

    // Left-align the policy label in a six-character field.
    cout << left << setw(6) << name;

    // Print time labels 0 through lastInstant, repeating the final digit after 9.
    for (int t = 0; t <= lastInstant; t++)
        cout << t % 10 << " ";

    // Create a separator sized for the timeline and row label.
    string line(2 * lastInstant + 8, '-');

    cout << "\n" << line << "\n";

    // Print one row per process, preserving the exact column separators and spaces.
    for (int i = 0; i < processes.size(); i++) {

        cout << processes[i].name << "     |";

        for (char c : trace[i])
            cout << c << "|";

        cout << " \n";
    }

    cout << line << "\n\n";
}

// Print per-process arrival, service, finish, turnaround and normalized turnaround.
// name is the policy label and processes holds the completed simulation records.
// Compute means from all records; do not modify them.
void printStats(const string& name,
                const vector<Process>& processes) {

    int n = processes.size();
    double totalTurn = 0, totalNorm = 0;

    // Right-align integer fields and keep the reference output labels unchanged.
    cout << right << name << "\n";

    cout << "Process    |";
    for (const Process& p : processes)
        cout << setw(3) << p.name << "  |";

    cout << "\nArrival    |";
    for (const Process& p : processes)
        cout << setw(3) << p.arrival << "  |";

    cout << "\nService    |";
    for (const Process& p : processes)
        cout << setw(3) << p.service << "  |";

    cout << " Mean|\nFinish     |";
    for (const Process& p : processes)
        cout << setw(3) << p.finish << "  |";

    cout << "-----|\nTurnaround |";

    for (const Process& p : processes) {
        // Turnaround includes both waiting and execution: finish minus arrival.
        int turn = p.finish - p.arrival;
        totalTurn += turn;
        cout << setw(3) << turn << "  |";
    }

    // Print means and normalized values with two digits after the decimal point.
    cout << fixed << setprecision(2);
    cout << setw(5) << totalTurn / n << "|";

    cout << "\nNormTurn   |";

    for (const Process& p : processes) {
        // Normalized turnaround is turnaround divided by original service time.
        double norm = (double)(p.finish - p.arrival) / p.service;
        totalNorm += norm;
        cout << setw(5) << norm << "|";
    }

    // Print the normalized mean and the required blank line between policy results.
    cout << setw(5) << totalNorm / n << "|\n\n";
}