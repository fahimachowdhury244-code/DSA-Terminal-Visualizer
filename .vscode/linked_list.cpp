#include <bits/stdc++.h>
using namespace std;

const string GREEN = "\033[32m";
const string RED = "\033[31m";
const string YELLOW = "\033[33m";
const string RESET = "\033[0m";

struct Node {
    int value;
    Node *next = NULL;
};

Node *head = NULL;

// Shows the linked list with arrows.
void displayList() {
    Node *temp = head;

    cout << YELLOW << "\nLinked List: " << RESET;

    if (head == NULL) {
        cout << "NULL (Empty)" << endl;
        return;
    }

    while (temp != NULL) {
        cout << "[" << temp->value << "] -> ";
        temp = temp->next;
    }

    cout << "NULL" << endl;
}

// Shows the result, complexity, and updated list.
void showResult(string message, string time, bool success) {
    if (success)
        cout << GREEN << message << RESET << endl;
    else
        cout << RED << message << RESET << endl;

    cout << "Time Complexity: " << time << endl;
    cout << "Space Complexity: O(1) extra space" << endl;

    displayList();
}

// Inserts a new node at the beginning.
// Parameter: value to insert.
// Return: nothing.
// Time Complexity: O(1).
void insertAtBeginning(int value) {
    Node *temp = new Node();

    temp->value = value;
    temp->next = head;
    head = temp;

    showResult("Node inserted at beginning.", "O(1)", true);
}

// Inserts a new node at the end.
// Parameter: value to insert.
// Return: nothing.
// Time Complexity: O(n).
void insertAtEnd(int value) {
    Node *temp = new Node();

    temp->value = value;

    if (head == NULL) {
        head = temp;
    } else {
        Node *current = head;

        while (current->next != NULL) {
            current = current->next;
        }

        current->next = temp;
    }

    showResult("Node inserted at end.", "O(n)", true);
}

// Inserts a node at a given position (starting from 1).
// Parameters: value and position.
// Return: nothing.
// Time Complexity: O(n).
void insertAtPosition(int value, int position) {
    if (position < 1) {
        showResult("Invalid position.", "O(1)", false);
        return;
    }

    if (position == 1) {
        insertAtBeginning(value);
        return;
    }

    Node *current = head;

    for (int i = 1; i < position - 1 && current != NULL; i++) {
        current = current->next;
    }

    if (current == NULL) {
        showResult("Position is out of bound.", "O(n)", false);
        return;
    }

    Node *temp = new Node();
    temp->value = value;
    temp->next = current->next;
    current->next = temp;

    showResult("Node inserted at position.", "O(n)", true);
}

// Deletes a node from a given position (starting from 1).
// Parameter: position.
// Return: nothing.
// Time Complexity: O(n).
void deleteNode(int position) {
    if (head == NULL || position < 1) {
        showResult("Cannot delete. Invalid position or empty list.", "O(1)", false);
        return;
    }

    Node *temp = head;

    if (position == 1) {
        head = head->next;
        delete temp;

        showResult("First node deleted.", "O(1)", true);
        return;
    }

    Node *previous = NULL;

    for (int i = 1; i < position && temp != NULL; i++) {
        previous = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        showResult("Position is out of bound.", "O(n)", false);
        return;
    }

    previous->next = temp->next;
    delete temp;

    showResult("Node deleted successfully.", "O(n)", true);
}

// Searches for a value in the linked list.
// Parameter: value to search.
// Return: nothing.
// Time Complexity: O(n).
void searchNode(int value) {
    Node *temp = head;
    int position = 1;

    while (temp != NULL) {
        if (temp->value == value) {
            cout << GREEN << "Value found at position: "
                 << position << RESET << endl;

            cout << "Time Complexity: O(n)" << endl;
            cout << "Space Complexity: O(1) extra space" << endl;
            displayList();
            return;
        }

        temp = temp->next;
        position++;
    }

    showResult("Value not found.", "O(n)", false);
}

// Displays the linked list.
// Parameter: none.
// Return: nothing.
// Time Complexity: O(n).
void display() {
    cout << "Time Complexity: O(n)" << endl;
    cout << "Space Complexity: O(1) extra space" << endl;
    displayList();
}

// Frees all dynamically allocated nodes.
// Parameter: none.
// Return: nothing.
// Time Complexity: O(n).
void clearList() {
    while (head != NULL) {
        Node *temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    int choice, value, position;

    while (true) {
        cout << "\n===== SINGLY LINKED LIST =====\n";
        cout << "1. Insert at Beginning\n";
        cout << "2. Insert at End\n";
        cout << "3. Insert at Any Position\n";
        cout << "4. Delete a Node\n";
        cout << "5. Search a Node\n";
        cout << "6. Display List\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 0) {
            clearList();
            cout << GREEN << "Exiting Linked List!" << RESET << endl;
            break;
        }

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                insertAtBeginning(value);
                break;

            case 2:
                cout << "Enter value: ";
                cin >> value;
                insertAtEnd(value);
                break;

            case 3:
                cout << "Enter value: ";
                cin >> value;
                cout << "Enter position: ";
                cin >> position;
                insertAtPosition(value, position);
                break;

            case 4:
                cout << "Enter position to delete: ";
                cin >> position;
                deleteNode(position);
                break;

            case 5:
                cout << "Enter value to search: ";
                cin >> value;
                searchNode(value);
                break;

            case 6:
                display();
                break;

            default:
                cout << RED << "Invalid choice!" << RESET << endl;
        }
    }

    return 0;
}