#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>

using namespace std;

// Shared process record. Schedulers operate on a copy created by main.
struct Process {
    // Single-character process identifier (also the trace row label).
    char name;
    // Time when the process becomes eligible for CPU service.
    int arrival;
    // Original required CPU service for policies 1-7.
    int service;
    // Unfinished service for policies 1-7; Aging uses this to save initial priority.
    int remaining;
    // Completion time for service-based policies; Aging leaves it at zero.
    int finish;
    // Initial priority from input and mutable effective priority during Aging.
    int priority;
};

// Scheduling interface: processes is updated in place; trace is filled with
// spaces (inactive), dots (waiting) and stars (running). lastInstant limits
// trace length. Service-based policies simulate to completion; Aging stops at
// lastInstant. RR and Aging additionally take a positive quantum.
// FCFS: arrival order, then input order.
void FCFS(vector<Process>& processes,int lastInstant,vector<string>& trace);
// Round Robin: FIFO with arrivals before requeued jobs at a quantum boundary.
void RR(vector<Process>& processes,int lastInstant,int quantum,vector<string>& trace);
// Feedback: highest nonempty queue, FIFO ties, one unit per turn.
void FB1(vector<Process>& processes,int lastInstant,vector<string>& trace);
// Shortest Process Next: minimum service, then arrival, then input order.
void SPN(vector<Process>& processes, int lastInstant, vector<string>& trace);
// Shortest Remaining Time: minimum remaining, then arrival, then input order.
void SRT(vector<Process>& processes,int lastInstant,vector<string>& trace);
// Highest Response Ratio Next: maximum ratio, then input order.
void HRRN(vector<Process>& processes,int lastInstant,vector<string>& trace);
// Feedback: highest nonempty queue, FIFO ties, quantum 2^level.
void FB2i(vector<Process>& processes, int lastInstant, vector<string>& trace);
// Aging: highest effective priority, then FIFO-style age; quantum before horizon.
void Aging(vector<Process>& processes, int quantum, int lastInstant, vector<string>& trace);
// Print timeline with policy name and time horizon; read-only process and trace inputs.
void printTrace(const string& name,const vector<Process>& processes,int lastInstant,const vector<string>& trace);
// Print statistics with policy name and process records; no mutation.
void printStats(const string& name,const vector<Process>& processes);
#endif


