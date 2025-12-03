#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int pid[100], at[100], bt[100], ct[100], tat[100], wt[100];

    // Input
    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        cout << "Arrival Time of P" << pid[i] << ": ";
        cin >> at[i];
        cout << "Burst Time of P" << pid[i] << ": ";
        cin >> bt[i];
    }

    // Sort by Arrival Time
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (at[j] > at[j + 1]) {
                swap(at[j], at[j + 1]);
                swap(bt[j], bt[j + 1]);
                swap(pid[j], pid[j + 1]);
            }
        }
    }

    int time = 0;
    float totalTAT = 0, totalWT = 0;

    // Calculate CT, TAT, WT
    for (int i = 0; i < n; i++) {
        if (time < at[i]) {
            time = at[i];  // CPU idle
        }

        ct[i] = time + bt[i];
        time = ct[i];

        tat[i] = ct[i] - at[i];
        wt[i]  = tat[i] - bt[i];

        totalTAT += tat[i];
        totalWT  += wt[i];
    }

    // Output Table
    cout << "\n-----------------------------------------------\n";
    cout << "PID\tAT\tBT\tCT\tTAT\tWT\n";
    cout << "-----------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << pid[i] << "\t" << at[i] << "\t" << bt[i]
             << "\t" << ct[i] << "\t" << tat[i]
             << "\t" << wt[i] << endl;
    }

    cout << "-----------------------------------------------\n";
    cout << "Total TAT = " << totalTAT << endl;
    cout << "Total WT  = " << totalWT << endl;
    cout << "Average TAT = " << totalTAT / n << endl;
    cout << "Average WT  = " << totalWT / n << endl;

    return 0;
}

