#include <iostream>
using namespace std;

void selectionSort(int arr[], int n) {

    for(int i=0;i<n-1;i++) {

        int minIndex = i;

        for(int j=i+1;j<n;j++) {
            if(arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        swap(arr[i], arr[minIndex]);
    }

    cout << "Sorted Array: ";

    for(int i=0;i<n;i++) {
        cout << arr[i] << " ";
    }

    cout << endl;
}

void fcfs(int at[], int bt[], int n) {

    int ct[n], tat[n], wt[n];

    ct[0] = at[0] + bt[0];

    for(int i=1;i<n;i++) {
        ct[i] = ct[i-1] + bt[i];
    }

    for(int i=0;i<n;i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
    }

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";

    for(int i=0;i<n;i++) {
        cout << i+1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }
}

int main() {

    int arr[] = {64,25,12,22,11};
    int n = 5;

    selectionSort(arr,n);

    int at[] = {0,1,2};
    int bt[] = {5,3,8};

    fcfs(at,bt,3);

    return 0;
}