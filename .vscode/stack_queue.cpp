
#include <iostream>
using namespace std;

const int MAX_SIZE = 5;

// Colors
string green = "\033[32m";
string red = "\033[31m";
string yellow = "\033[33m";
string reset = "\033[0m";

// Stack
int stackArray[MAX_SIZE];
int top = -1;

// Circular Queue
int queueArray[MAX_SIZE];
int front = -1;
int rear = -1;
int queueCount = 0;

// Display Stack
// Time Complexity: O(n).
void displayStack() {

    if (top == -1) {
        cout << red << "Stack is empty!\n" << reset;
        return;
    }

    cout << "\nStack (Top to Bottom):\n";

    for (int i = top; i >= 0; i--) {
        cout << "| " << stackArray[i] << " |\n";
    }

    cout << "-----\n";
    cout << "TOP Position: " << top + 1 << endl;
}

// Push
// Time Complexity: O(1).
void push(int value) {

    if (top == MAX_SIZE - 1) {
        cout << red << "Stack Overflow! Stack is full.\n" << reset;
        return;
    }

    top++;
    stackArray[top] = value;

    cout << green << "Element pushed successfully!\n" << reset;
    cout << "Explanation: " << value
         << " was added to the top of the stack.\n";

    cout << yellow << "Time Complexity: O(1)\n" << reset;
    cout << yellow << "Space Complexity: O(1) extra space\n" << reset;

    displayStack();
}

// Pop
// Time Complexity: O(1).
void pop() {

    if (top == -1) {
        cout << red << "Stack Underflow! Stack is empty.\n" << reset;
        return;
    }

    cout << green << "Deleted element: "
         << stackArray[top] << reset << endl;

    top--;

    cout << "Explanation: The top element was removed.\n";
    cout << yellow << "Time Complexity: O(1)\n" << reset;
    cout << yellow << "Space Complexity: O(1) extra space\n" << reset;

    displayStack();
}

// Peek
// Time Complexity: O(1).
void peek() {

    if (top == -1) {
        cout << red << "Stack is empty!\n" << reset;
        return;
    }

    cout << green << "Top element: "
         << stackArray[top] << reset << endl;

    cout << "Explanation: Shows the top element without deleting it.\n";
    cout << yellow << "Time Complexity: O(1)\n" << reset;
    cout << yellow << "Space Complexity: O(1) extra space\n" << reset;
}

// Display Circular Queue
// Time Complexity: O(n).
void displayQueue() {

    if (queueCount == 0) {
        cout << red << "Queue is empty!\n" << reset;
        return;
    }

    cout << "\nCircular Queue: ";

    int i = front;

    for (int j = 0; j < queueCount; j++) {
        cout << queueArray[i] << " ";
        i = (i + 1) % MAX_SIZE;
    }

    cout << "\nFRONT Position: " << front + 1;
    cout << "\nREAR Position: " << rear + 1 << endl;
}

// Enqueue
// Time Complexity: O(1).
void enqueue(int value) {

    if (queueCount == MAX_SIZE) {
        cout << red << "Queue Overflow! Queue is full.\n" << reset;
        return;
    }

    if (queueCount == 0) {
        front = 0;
        rear = 0;
    }
    else {
        rear = (rear + 1) % MAX_SIZE;
    }

    queueArray[rear] = value;
    queueCount++;

    cout << green << "Element inserted successfully!\n" << reset;
    cout << "Explanation: " << value
         << " was added at the rear of the queue.\n";

    cout << yellow << "Time Complexity: O(1)\n" << reset;
    cout << yellow << "Space Complexity: O(1) extra space\n" << reset;

    displayQueue();
}

// Dequeue
// Time Complexity: O(1).
void dequeue() {

    if (queueCount == 0) {
        cout << red << "Queue Underflow! Queue is empty.\n" << reset;
        return;
    }

    cout << green << "Deleted element: "
         << queueArray[front] << reset << endl;

    queueCount--;

    if (queueCount == 0) {
        front = -1;
        rear = -1;
    }
    else {
        front = (front + 1) % MAX_SIZE;
    }

    cout << "Explanation: The front element was removed.\n";

    cout << yellow << "Time Complexity: O(1)\n" << reset;
    cout << yellow << "Space Complexity: O(1) extra space\n" << reset;

    displayQueue();
}

// Show Front
// Time Complexity: O(1).
void showFront() {

    if (queueCount == 0) {
        cout << red << "Queue is empty!\n" << reset;
        return;
    }

    cout << green << "Front element: "
         << queueArray[front] << reset << endl;

    cout << "FRONT Position: " << front + 1 << endl;

    cout << yellow << "Time Complexity: O(1)\n" << reset;
    cout << yellow << "Space Complexity: O(1) extra space\n" << reset;
}

// Stack Menu
void stackMenu() {

    int choice, value;

    do {
        cout << "\n========== STACK ==========\n";
        cout << "1. Push\n";
        cout << "2. Pop\n";
        cout << "3. Peek\n";
        cout << "4. Display\n";
        cout << "0. Back\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                cout << "Enter value: ";
                cin >> value;
                push(value);
                break;

            case 2:
                pop();
                break;

            case 3:
                peek();
                break;

            case 4:
                displayStack();
                cout << "Time Complexity: O(n)\n";
                cout << "Space Complexity: O(1) extra space\n";
                break;

            case 0:
                break;

            default:
                cout << red << "Invalid choice!\n" << reset;
        }

    } while (choice != 0);
}

// Queue Menu
void queueMenu() {

    int choice, value;

    do {
        cout << "\n====== CIRCULAR QUEUE ======\n";
        cout << "1. Enqueue\n";
        cout << "2. Dequeue\n";
        cout << "3. Show Front\n";
        cout << "4. Display\n";
        cout << "0. Back\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
    if (queueCount == MAX_SIZE) {
        cout << red << "Queue Overflow! Queue is full.\n" << reset;
    }
    else {
        cout << "Enter value: ";
        cin >> value;
        enqueue(value);
    }
    break;
            case 2:
                dequeue();
                break;

            case 3:
                showFront();
                break;

            case 4:
                displayQueue();
                cout << "Time Complexity: O(n)\n";
                cout << "Space Complexity: O(1) extra space\n";
                break;

            case 0:
                break;

            default:
                cout << red << "Invalid choice!\n" << reset;
        }

    } while (choice != 0);
}

// Main function
int main() {

    int choice;

    do {
        cout << "\n================================\n";
        cout << "       STACK AND QUEUE\n";
        cout << "================================\n";

        cout << "1. Stack\n";
        cout << "2. Circular Queue\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                stackMenu();
                break;

            case 2:
                queueMenu();
                break;

            case 0:
                cout << "Exiting program!\n";
                break;

            default:
                cout << red << "Invalid choice!\n" << reset;
        }

    } while (choice != 0);

    return 0;
}
