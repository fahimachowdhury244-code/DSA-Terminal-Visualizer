
#include <iostream>
using namespace std;

const int MAX_SIZE = 100;

int arr[MAX_SIZE];
int elementCount = 0;

// Colors
string green = "\033[32m";
string red = "\033[31m";
string yellow = "\033[33m";
string reset = "\033[0m";

// Display array
// Purpose: Shows array positions and values.
// Parameters: None.
// Return: Nothing.
// Time Complexity: O(n).
void display() {
    if (elementCount == 0) {
        cout << red << "Array is empty!\n" << reset;
        return;
    }

    cout << "\nIndex: ";

    for (int i = 0; i < elementCount; i++) {
        cout << i + 1 << "   ";
    }

    cout << "\nValue: ";

    for (int i = 0; i < elementCount; i++) {
        cout << arr[i] << "   ";
    }

    cout << endl;
}

// Show operation result and complexity
// Purpose: Shows explanation, complexity and updated array.
// Parameters: Message, time complexity and operation status.
// Return: Nothing.
// Time Complexity: O(n), because it displays the array.
void showResult(string message, string time, bool success) {

    if (success) {
        cout << green << "\n" << message << reset << endl;
    }
    else {
        cout << red << "\n" << message << reset << endl;
    }

    cout << yellow << "Time Complexity: " << time << reset << endl;
    cout << yellow << "Space Complexity: O(1) extra space" << reset << endl;

    cout << "\nUpdated Array:\n";
    display();
}

// Insert element
// Purpose: Inserts an element at a given position.
// Parameters: None.
// Return: Nothing.
// Time Complexity: O(n).
void insertElement() {

    if (elementCount == MAX_SIZE) {
        showResult("Array is full!", "O(1)", false);
        return;
    }

    int position, value;

    cout << "Enter position (1 to " << elementCount + 1 << "): ";
    cin >> position;

    if (position < 1 || position > elementCount + 1) {
        showResult("Invalid position!", "O(1)", false);
        return;
    }

    cout << "Enter value: ";
    cin >> value;

    int index = position - 1;

    for (int i = elementCount; i > index; i--) {
        arr[i] = arr[i - 1];
    }

    arr[index] = value;
    elementCount++;

    showResult("Element inserted successfully!",
               "O(n)", true);
}

// Delete element
// Purpose: Deletes an element from a given position.
// Parameters: None.
// Return: Nothing.
// Time Complexity: O(n).
void deleteElement() {

    if (elementCount == 0) {
        showResult("Array is empty!", "O(1)", false);
        return;
    }

    int position;

    cout << "Enter position to delete: ";
    cin >> position;

    if (position < 1 || position > elementCount) {
        showResult("Invalid position!", "O(1)", false);
        return;
    }

    int index = position - 1;

    for (int i = index; i < elementCount - 1; i++) {
        arr[i] = arr[i + 1];
    }

    elementCount--;

    showResult("Element deleted successfully!",
               "O(n)", true);
}

// Update element
// Purpose: Changes the value at a given position.
// Parameters: None.
// Return: Nothing.
// Time Complexity: O(1).
void updateElement() {

    if (elementCount == 0) {
        showResult("Array is empty!", "O(1)", false);
        return;
    }

    int position, value;

    cout << "Enter position to update: ";
    cin >> position;

    if (position < 1 || position > elementCount) {
        showResult("Invalid position!", "O(1)", false);
        return;
    }

    cout << "Enter new value: ";
    cin >> value;

    arr[position - 1] = value;

    showResult("Element updated successfully!",
               "O(1)", true);
}

// Search element
// Purpose: Searches for a value in the array.
// Parameters: None.
// Return: Nothing.
// Time Complexity: O(n).
void searchElement() {

    if (elementCount == 0) {
        showResult("Array is empty!", "O(1)", false);
        return;
    }

    int value;
    bool found = false;

    cout << "Enter value to search: ";
    cin >> value;

    for (int i = 0; i < elementCount; i++) {

        if (arr[i] == value) {
            cout << green << "Found at position: "
                 << i + 1 << reset << endl;

            found = true;
        }
    }

    if (!found) {
        cout << red << "Element not found!" << reset << endl;
    }

    showResult("Search completed.",
               "O(n)", true);
}

// Main function
// Purpose: Displays the menu and calls the required functions.
// Parameters: None.
// Return: 0 when the program ends.
// Time Complexity: Depends on the selected operations.
int main() {

    int choice;

    do {
        cout << "\n================================\n";
        cout << "          STATIC ARRAY\n";
        cout << "================================\n";

        cout << "1. Insert Element\n";
        cout << "2. Delete Element\n";
        cout << "3. Update Element\n";
        cout << "4. Search Element\n";
        cout << "5. Display Array\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                insertElement();
                break;

            case 2:
                deleteElement();
                break;

            case 3:
                updateElement();
                break;

            case 4:
                searchElement();
                break;

            case 5:
                showResult("Array displayed successfully.",
                           "O(n)", true);
                break;

            case 0:
                cout << "Exiting Static Array!\n";
                break;

            default:
                cout << red << "Invalid choice!" << reset << endl;
        }

    } while (choice != 0);

    return 0;
}
