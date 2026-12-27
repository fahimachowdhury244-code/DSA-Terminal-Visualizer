
#include <iostream>
using namespace std;

int *Array;
int currentSize = 0;
int capacity = 5;

// Colors
string green = "\033[32m";
string red = "\033[31m";
string yellow = "\033[33m";
string reset = "\033[0m";

// Display array
// Purpose: Shows array elements, size and capacity.
// Parameters: None.
// Return: Nothing.
// Time Complexity: O(n).
void display() {

    cout << "\nArray: ";

    if (currentSize == 0) {
        cout << "Empty";
    }

    for (int i = 0; i < currentSize; i++) {
        cout << Array[i] << " ";
    }

    cout << "\nSize: " << currentSize;
    cout << "\nCapacity: " << capacity << endl;
}

// Show result
// Purpose: Shows message, complexity and updated array.
// Parameters: Message, time complexity and success status.
// Return: Nothing.
// Time Complexity: O(n) because display() takes O(n).
void showResult(string message, string time, bool success) {

    if (success) {
        cout << green << message << reset << endl;
    }
    else {
        cout << red << message << reset << endl;
    }

    cout << yellow << "Time Complexity: " << time << reset << endl;
    cout << yellow << "Space Complexity: O(1) extra space" << reset << endl;

    display();
}

// Resize array
// Purpose: Changes the capacity of the array.
// Parameters: New capacity.
// Return: Nothing.
// Time Complexity: O(n).
void resize(int newCapacity) {

    int *newArray = new int[newCapacity];

    for (int i = 0; i < currentSize; i++) {
        newArray[i] = Array[i];
    }

    delete[] Array;

    Array = newArray;
    capacity = newCapacity;

    cout << yellow << "Array resized successfully!\n" << reset;
}

// Push element
// Purpose: Inserts an element at the end.
// Parameters: Value to insert.
// Return: Nothing.
// Time Complexity: Amortized O(1), worst case O(n).
void push(int value) {

    if (currentSize == capacity) {
        resize(capacity * 2);
    }

    Array[currentSize] = value;
    currentSize++;

    showResult("Element pushed successfully!",
               "Amortized O(1), worst case O(n)", true);
}

// Pop element
// Purpose: Removes the last element.
// Parameters: None.
// Return: Nothing.
// Time Complexity: O(1).
void pop() {

    if (currentSize == 0) {
        showResult("Array is empty!", "O(1)", false);
        return;
    }

    currentSize--;

    showResult("Last element removed successfully!",
               "O(1)", true);
}

// Insert at position
// Purpose: Inserts an element at a given position.
// Parameters: Position and value.
// Return: Nothing.
// Time Complexity: O(n).
void insertElement(int position, int value) {

    if (position < 1 || position > currentSize + 1) {
        showResult("Invalid position!", "O(1)", false);
        return;
    }

    if (currentSize == capacity) {
        resize(capacity * 2);
    }

    int index = position - 1;

    for (int i = currentSize; i > index; i--) {
        Array[i] = Array[i - 1];
    }

    Array[index] = value;
    currentSize++;

    showResult("Element inserted successfully!",
               "O(n)", true);
}

// Delete from position
// Purpose: Deletes an element from a given position.
// Parameters: Position to delete.
// Return: Nothing.
// Time Complexity: O(n).
void deleteElement(int position) {

    if (position < 1 || position > currentSize) {
        showResult("Invalid position!", "O(1)", false);
        return;
    }

    int index = position - 1;

    for (int i = index; i < currentSize - 1; i++) {
        Array[i] = Array[i + 1];
    }

    currentSize--;

    showResult("Element deleted successfully!",
               "O(n)", true);
}

// Update element
// Purpose: Changes the value at a given position.
// Parameters: Position and new value.
// Return: Nothing.
// Time Complexity: O(1).
void updateElement(int position, int value) {

    if (position < 1 || position > currentSize) {
        showResult("Invalid position!", "O(1)", false);
        return;
    }

    Array[position - 1] = value;

    showResult("Element updated successfully!",
               "O(1)", true);
}

// Search element
// Purpose: Searches for a value in the array.
// Parameters: Value to search.
// Return: Nothing.
// Time Complexity: O(n).
void searchElement(int value) {

    bool found = false;

    for (int i = 0; i < currentSize; i++) {

        if (Array[i] == value) {
            cout << green << "Found at position: "
                 << i + 1 << reset << endl;

            found = true;
        }
    }

    if (!found) {
        cout << red << "Element not found!" << reset << endl;
    }

    cout << yellow << "Time Complexity: O(n)" << reset << endl;
    cout << yellow << "Space Complexity: O(1) extra space" << reset << endl;

    display();
}

// Main function
// Purpose: Shows menu and calls the required functions.
// Parameters: None.
// Return: 0 when program ends.
int main() {

    Array = new int[capacity];

    int choice, position, value, newCapacity;

    do {

        cout << "\n================================\n";
        cout << "          DYNAMIC ARRAY\n";
        cout << "================================\n";

        cout << "1. Insert Element\n";
        cout << "2. Delete Element\n";
        cout << "3. Update Element\n";
        cout << "4. Search Element\n";
        cout << "5. Push\n";
        cout << "6. Pop\n";
        cout << "7. Resize\n";
        cout << "8. Display Array\n";
        cout << "0. Exit\n";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                cout << "Enter position: ";
                cin >> position;

                cout << "Enter value: ";
                cin >> value;

                insertElement(position, value);
                break;

            case 2:
                cout << "Enter position to delete: ";
                cin >> position;

                deleteElement(position);
                break;

            case 3:
                cout << "Enter position to update: ";
                cin >> position;

                cout << "Enter new value: ";
                cin >> value;

                updateElement(position, value);
                break;

            case 4:
                cout << "Enter value to search: ";
                cin >> value;

                searchElement(value);
                break;

            case 5:
                cout << "Enter value: ";
                cin >> value;

                push(value);
                break;

            case 6:
                pop();
                break;

            case 7:
                cout << "Enter new capacity: ";
                cin >> newCapacity;

                if (newCapacity < currentSize || newCapacity <= 0) {
                    showResult("Invalid capacity!",
                               "O(1)", false);
                }
                else if (newCapacity == capacity) {
                    showResult("Capacity is already the same!",
                               "O(1)", true);
                }
                else {
                    resize(newCapacity);

                    showResult("Capacity changed successfully!",
                               "O(n)", true);
                }
                break;

            case 8:
                showResult("Array displayed successfully!",
                           "O(n)", true);
                break;

            case 0:
                cout << "Exiting Dynamic Array!\n";
                break;

            default:
                cout << red << "Invalid choice!" << reset << endl;
        }

    } while (choice != 0);

    delete[] Array;

    return 0;
}
