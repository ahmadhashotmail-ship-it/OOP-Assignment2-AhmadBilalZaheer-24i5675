#include <iostream>
using namespace std;

void printArray(int arr[], int len) 
{
    for (int i = 0; i < len; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void generatePattern(int n, int arr[], int len) {
    //printing the partitionm 
    printArray(arr, len);

    //finding the rightmost element greater than 1
    int remaining_vals = 0;
    int i = len - 1;
    while (i >= 0 && arr[i] == 1) {
        remaining_vals += arr[i];
        i--;
    }

    // If all elements are 1, stop recursion
    if (i < 0)
        return;

    // Reduce this element by 1
    arr[i]--;
    remaining_vals++;

    // Distribute the remainder as equal to arr[i] if possible
    while (remaining_vals > arr[i]) {
        arr[i + 1] = arr[i];
        remaining_vals -= arr[i];
        i++;
    }

    // Put the remaining value
    arr[i + 1] = remaining_vals;
    len = i + 2;

    // Recurse
    generatePattern(n, arr, len);
}

void PrintPattern(int &n) {
    int arr[100];  // sufficient size
    arr[0] = n;
    generatePattern(n, arr, 1);
}

int main() {
    int n;
    cout << "Enter any number = ";
    cin >> n;

    PrintPattern(n);
    return 0;
}
