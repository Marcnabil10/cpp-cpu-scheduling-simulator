# OS Lab 6 - CPU Scheduling

This program simulates 8 CPU scheduling algorithms: FCFS, RR, SPN, SRT, HRRN, FB-1, FB-2i and Aging.

## How to run

On Ubuntu, with `g++` and `make` installed, open a terminal in the project folder and compile:

```bash
make
```

Run the program using an input file (for example, from the separately provided test cases):

```bash
./lab6 < testcases/01a-input.txt
```

You can also run `./lab6` and type the input directly. The program reads from standard input and writes to standard output.

## Output

- trace: `*` means running and `.` means waiting.
- stats: shows the finish time, turnaround time and normalized turnaround time.

## Testing

Place the provided `testcases` folder in the project directory before running the following command. No output from `diff` means the test passed.

```bash
./lab6 < testcases/01a-input.txt | diff testcases/01a-output.txt -
```

The program was tested on Ubuntu and all 36 test cases passed.

To remove the executable, use `make clean`.
