/*
 * OS Process Scheduling Simulator
 * Language: C
 * Algorithms: FCFS, non-preemptive SJF, Round Robin
 */

#include <stdio.h>
#include <string.h>

#define MAX_PROCESSES 10
#define MAX_SEGMENTS 500

typedef struct {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int waiting;
    int turnaround;
} Process;

typedef struct {
    int pid;
    int start;
    int end;
} Segment;

void sortByArrival(Process p[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (p[j].arrival > p[j + 1].arrival ||
               (p[j].arrival == p[j + 1].arrival && p[j].pid > p[j + 1].pid)) {
                Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

void addSegment(Segment schedule[], int *count, int pid, int start, int end) {
    if (*count < MAX_SEGMENTS) {
        schedule[*count].pid = pid;
        schedule[*count].start = start;
        schedule[*count].end = end;
        (*count)++;
    }
}

void runFCFS(Process p[], int n, Segment schedule[], int *count) {
    int i, time = 0;
    sortByArrival(p, n);

    for (i = 0; i < n; i++) {
        if (time < p[i].arrival)
            time = p[i].arrival;

        addSegment(schedule, count, p[i].pid, time, time + p[i].burst);
        time += p[i].burst;
        p[i].completion = time;
    }
}

void runSJF(Process p[], int n, Segment schedule[], int *count) {
    int completed = 0, time = 0;
    int done[MAX_PROCESSES] = {0};

    while (completed < n) {
        int i, chosen = -1;

        for (i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time) {
                if (chosen == -1 || p[i].burst < p[chosen].burst ||
                   (p[i].burst == p[chosen].burst && p[i].arrival < p[chosen].arrival)) {
                    chosen = i;
                }
            }
        }

        if (chosen == -1) {
            int nextArrival = 2147483647;
            for (i = 0; i < n; i++) {
                if (!done[i] && p[i].arrival < nextArrival)
                    nextArrival = p[i].arrival;
            }
            time = nextArrival;
            continue;
        }

        addSegment(schedule, count, p[chosen].pid, time, time + p[chosen].burst);
        time += p[chosen].burst;
        p[chosen].completion = time;
        done[chosen] = 1;
        completed++;
    }
}

void runRoundRobin(Process p[], int n, int quantum, Segment schedule[], int *count) {
    int queue[MAX_SEGMENTS], front = 0, rear = 0;
    int added[MAX_PROCESSES] = {0};
    int completed = 0, time = 0, i;

    for (i = 0; i < n; i++)
        p[i].remaining = p[i].burst;

    while (completed < n) {
        for (i = 0; i < n; i++) {
            if (!added[i] && p[i].arrival <= time) {
                queue[rear++] = i;
                added[i] = 1;
            }
        }

        if (front == rear) {
            int nextArrival = 2147483647;
            for (i = 0; i < n; i++) {
                if (!added[i] && p[i].arrival < nextArrival)
                    nextArrival = p[i].arrival;
            }
            time = nextArrival;
            continue;
        }

        int index = queue[front++];
        int runTime = (p[index].remaining < quantum) ? p[index].remaining : quantum;

        addSegment(schedule, count, p[index].pid, time, time + runTime);
        time += runTime;
        p[index].remaining -= runTime;

        for (i = 0; i < n; i++) {
            if (!added[i] && p[i].arrival <= time) {
                queue[rear++] = i;
                added[i] = 1;
            }
        }

        if (p[index].remaining > 0) {
            queue[rear++] = index;
        } else {
            p[index].completion = time;
            completed++;
        }
    }
}

void displayResults(Process p[], int n, Segment schedule[], int count, const char *name) {
    int i;
    double totalWaiting = 0.0, totalTurnaround = 0.0;

    for (i = 0; i < n; i++) {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
        totalWaiting += p[i].waiting;
        totalTurnaround += p[i].turnaround;
    }

    printf("\n========== %s SCHEDULING ==========\n", name);
    printf("\nGantt-style execution sequence:\n");
    for (i = 0; i < count; i++)
        printf("| P%d (%d-%d) ", schedule[i].pid, schedule[i].start, schedule[i].end);
    printf("|\n\n");

    printf("PID\tArrival\tBurst\tCompletion\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t\t%d\t%d\n",
               p[i].pid, p[i].arrival, p[i].burst,
               p[i].completion, p[i].waiting, p[i].turnaround);
    }

    printf("\nAverage waiting time: %.2f\n", totalWaiting / n);
    printf("Average turnaround time: %.2f\n", totalTurnaround / n);
}

int main(void) {
    Process processes[MAX_PROCESSES];
    Segment schedule[MAX_SEGMENTS];
    int n, i, choice, quantum, segmentCount = 0;

    printf("========================================\n");
    printf("      OS PROCESS SCHEDULING SIMULATOR\n");
    printf("========================================\n");

    printf("Enter number of processes (1-%d): ", MAX_PROCESSES);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_PROCESSES) {
        printf("Invalid number of processes.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        printf("\nProcess P%d\n", i + 1);
        printf("Enter arrival time (0 or greater): ");
        if (scanf("%d", &processes[i].arrival) != 1 || processes[i].arrival < 0) {
            printf("Invalid arrival time.\n");
            return 1;
        }
        printf("Enter burst time (greater than 0): ");
        if (scanf("%d", &processes[i].burst) != 1 || processes[i].burst <= 0) {
            printf("Invalid burst time.\n");
            return 1;
        }
    }

    printf("\nSelect CPU scheduling algorithm:\n");
    printf("1. First Come, First Served (FCFS)\n");
    printf("2. Shortest Job First (SJF, non-preemptive)\n");
    printf("3. Round Robin (RR)\n");
    printf("Enter choice (1-3): ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 3) {
        printf("Invalid choice.\n");
        return 1;
    }

    if (choice == 1) {
        runFCFS(processes, n, schedule, &segmentCount);
        displayResults(processes, n, schedule, segmentCount, "FCFS");
    } else if (choice == 2) {
        runSJF(processes, n, schedule, &segmentCount);
        displayResults(processes, n, schedule, segmentCount, "SJF");
    } else {
        printf("Enter time quantum (greater than 0): ");
        if (scanf("%d", &quantum) != 1 || quantum <= 0) {
            printf("Invalid time quantum.\n");
            return 1;
        }
        runRoundRobin(processes, n, quantum, schedule, &segmentCount);
        displayResults(processes, n, schedule, segmentCount, "ROUND ROBIN");
    }

    return 0;
}
