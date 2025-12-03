#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int pid[100], at[100], bt[100], ct[100], tat[100], wt[100];
    int completed[100] = {0};

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        cout << "Arrival Time of P" << pid[i] << ": ";
        cin >> at[i];
        cout << "Burst Time of P" << pid[i] << ": ";
        cin >> bt[i];
    }

    int time = 0, completedCount = 0;
    float totalTAT = 0, totalWT = 0;

    while (completedCount < n) {
        int idx = -1;
        int minBT = 999999;

        // Find the shortest job among arrived & not completed
        for (int i = 0; i < n; i++) {
            if (at[i] <= time && completed[i] == 0 && bt[i] < minBT) {
                minBT = bt[i];
                idx = i;
            }
        }

        // If no process has arrived, CPU is idle ? move time forward
        if (idx == -1) {
            time++;
            continue;
        }

        // Execute process
        time += bt[idx];
        ct[idx] = time;
        tat[idx] = ct[idx] - at[idx];
        wt[idx] = tat[idx] - bt[idx];

        completed[idx] = 1;
        completedCount++;

        totalTAT += tat[idx];
        totalWT += wt[idx];
    }

    cout << "\n-----------------------------------------------\n";
    cout << "PID\tAT\tBT\tCT\tTAT\tWT\n";
    cout << "-----------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << pid[i] << "\t" 
             << at[i] << "\t" 
             << bt[i] << "\t" 
             << ct[i] << "\t" 
             << tat[i] << "\t" 
             << wt[i] << endl;
    }

    cout << "-----------------------------------------------\n";
    cout << "Total TAT = " << totalTAT << endl;
    cout << "Total WT  = " << totalWT << endl;
    cout << "Average TAT = " << totalTAT / n << endl;
    cout << "Average WT  = " << totalWT / n << endl;

    return 0;
}

