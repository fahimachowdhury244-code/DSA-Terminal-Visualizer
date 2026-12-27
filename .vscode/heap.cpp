
#include <iostream>
#include <algorithm>
using namespace std;

const int MAX_SIZE = 100;

const char* GREEN = "\033[32m";
const char* RED = "\033[31m";
const char* YELLOW = "\033[33m";
const char* RESET = "\033[0m";

int heap[MAX_SIZE];
int heapSize = 0;
bool isMinHeap = true;

// Checks whether a child has higher priority than its parent.
// Parameters: child value and parent value.
// Return: true or false.
// Time: O(1).
bool hasPriority(int child, int parent) {
    if (isMinHeap) {
        return child < parent;
    }

    return child > parent;
}

// Displays the heap as an array.
// Parameter: none.
// Return: nothing.
// Time: O(n).
void displayHeap() {
    cout << YELLOW << "\nHeap Array: " << RESET;

    if (heapSize == 0) {
        cout << "Empty" << endl;
        return;
    }

    cout << "[ ";
    for (int i = 0; i < heapSize; i++) {
        cout << heap[i] << " ";
    }
    cout << "]" << endl;

    cout << "Heap Tree:\n";

    for (int i = 0; i < heapSize; i++) {
        cout << "Index " << i
             << " : " << heap[i];

        if (i == 0) {
            cout << " (Root)";
        } else {
            cout << " (Parent: " << heap[(i - 1) / 2] << ")";
        }

        cout << endl;
    }
}

// Moves a node upward to maintain heap property.
// Parameter: index.
// Return: nothing.
// Time: O(log n).
void heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (hasPriority(heap[index], heap[parent])) {
            cout << YELLOW << "Swapping "
                 << heap[index] << " and "
                 << heap[parent] << RESET << endl;

            swap(heap[index], heap[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

// Moves a node downward to maintain heap property.
// Parameter: index.
// Return: nothing.
// Time: O(log n).
void heapifyDown(int index) {
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int best = index;

        if (left < heapSize &&
            hasPriority(heap[left], heap[best])) {
            best = left;
        }

        if (right < heapSize &&
            hasPriority(heap[right], heap[best])) {
            best = right;
        }

        if (best == index) {
            break;
        }

        cout << YELLOW << "Swapping "
             << heap[index] << " and "
             << heap[best] << RESET << endl;

        swap(heap[index], heap[best]);
        index = best;
    }
}

// Inserts a value into the heap.
// Parameter: value.
// Return: nothing.
// Time: O(log n).
void insertValue(int value) {
    if (heapSize == MAX_SIZE) {
        cout << RED << "Heap is full!" << RESET << endl;
        return;
    }

    heap[heapSize] = value;
    heapSize++;

    heapifyUp(heapSize - 1);

    cout << GREEN << "Value inserted successfully!" << RESET << endl;
    cout << "Time Complexity: O(log n)" << endl;
    cout << "Extra Space Complexity: O(1)" << endl;

    displayHeap();
}

// Deletes the root of the heap.
// Parameter: none.
// Return: nothing.
// Time: O(log n).
void deleteRoot() {
    if (heapSize == 0) {
        cout << RED << "Heap is empty!" << RESET << endl;
        return;
    }

    cout << GREEN << "Deleted root: "
         << heap[0] << RESET << endl;

    heap[0] = heap[heapSize - 1];
    heapSize--;

    if (heapSize > 0) {
        heapifyDown(0);
    }

    cout << "Time Complexity: O(log n)" << endl;
    cout << "Extra Space Complexity: O(1)" << endl;

    displayHeap();
}

// Builds a heap from multiple values.
// Parameter: none.
// Return: nothing.
// Time: O(n).
void buildHeap() {
    int count;

    cout << "How many values? ";
    cin >> count;

    if (count < 0 || count > MAX_SIZE) {
        cout << RED << "Invalid number of values!" << RESET << endl;
        return;
    }

    heapSize = 0;

    cout << "Enter " << count << " values:\n";

    for (int i = 0; i < count; i++) {
        cin >> heap[i];
        heapSize++;
    }

    for (int i = heapSize / 2 - 1; i >= 0; i--) {
        heapifyDown(i);
    }

    cout << GREEN << "Heap built successfully!" << RESET << endl;
    cout << "Time Complexity: O(n)" << endl;
    cout << "Extra Space Complexity: O(1)" << endl;

    displayHeap();
}

// Shows the heap menu.
// Parameter: none.
// Return: nothing.
// Time: O(1) per menu display.
void heapMenu() {
    int choice, value;

    while (true) {
        cout << "\n===== ";

        if (isMinHeap) {
            cout << "MIN HEAP";
        } else {
            cout << "MAX HEAP";
        }

        cout << " =====\n";
        cout << "1. Insert\n";
        cout << "2. Delete Root\n";
        cout << "3. Build Heap\n";
        cout << "4. Display Heap\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                insertValue(value);
                break;

            case 2:
                deleteRoot();
                break;

            case 3:
                buildHeap();
                break;

            case 4:
                displayHeap();
                cout << "Time Complexity: O(n)" << endl;
                cout << "Extra Space Complexity: O(1)" << endl;
                break;

            case 0:
                heapSize = 0;
                return;

            default:
                cout << RED << "Invalid choice!" << RESET << endl;
        }
    }
}

int main() {
    int choice;

    while (true) {
        cout << "\n===== PRIORITY QUEUE USING BINARY HEAP =====\n";
        cout << "1. Min Heap\n";
        cout << "2. Max Heap\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1 || choice == 2) {
            heapSize = 0;
            isMinHeap = (choice == 1);
            heapMenu();
        }
        else if (choice == 0) {
            cout << GREEN << "Exiting Heap!" << RESET << endl;
            break;
        }
        else {
            cout << RED << "Invalid choice!" << RESET << endl;
        }
    }

    return 0;
}
