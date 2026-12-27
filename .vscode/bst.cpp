
#include <iostream>
using namespace std;

const char* GREEN = "\033[32m";
const char* RED = "\033[31m";
const char* YELLOW = "\033[33m";
const char* RESET = "\033[0m";

struct Node {
    int data;
    Node* left;
    Node* right;
};

// Inserts a value into BST.
// Parameters: root - current tree, value - value to insert,
// inserted - indicates whether insertion was successful.
// Return: updated root.
// Time: O(log n) average, O(n) worst.
Node* insert(Node* root, int value, bool &inserted) {
    if (root == NULL) {
        Node* temp = new Node();
        temp->data = value;
        temp->left = NULL;
        temp->right = NULL;

        inserted = true;
        return temp;
    }

    if (value < root->data) {
        root->left = insert(root->left, value, inserted);
    }
    else if (value > root->data) {
        root->right = insert(root->right, value, inserted);
    }

    return root;
}

// Searches for a value in BST.
// Parameters: root and value.
// Return: true if found, otherwise false.
// Time: O(log n) average, O(n) worst.
bool search(Node* root, int value) {
    if (root == NULL) {
        return false;
    }

    if (root->data == value) {
        return true;
    }

    if (value < root->data) {
        return search(root->left, value);
    }

    return search(root->right, value);
}

// Finds the smallest value.
// Parameter: root.
// Return: node containing minimum value.
// Time: O(h).
Node* findMin(Node* root) {
    if (root == NULL || root->left == NULL) {
        return root;
    }

    return findMin(root->left);
}

// Finds the largest value.
// Parameter: root.
// Return: node containing maximum value.
// Time: O(h).
Node* findMax(Node* root) {
    if (root == NULL || root->right == NULL) {
        return root;
    }

    return findMax(root->right);
}

// Deletes a value from BST.
// Parameters: root - current tree, value - value to delete,
// deleted - indicates whether deletion was successful.
// Return: updated root.
// Time: O(log n) average, O(n) worst.
Node* deleteNode(Node* root, int value, bool &deleted) {
    if (root == NULL) {
        return NULL;
    }

    if (value < root->data) {
        root->left = deleteNode(root->left, value, deleted);
    }
    else if (value > root->data) {
        root->right = deleteNode(root->right, value, deleted);
    }
    else {
        deleted = true;

        // No left child.
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        // No right child.
        if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Two children.
        Node* temp = findMin(root->right);
        root->data = temp->data;

        bool removed = false;
        root->right = deleteNode(root->right, temp->data, removed);
    }

    return root;
}

// Displays BST sideways.
// Parameter: root and indentation space.
// Return: nothing.
// Time: O(n), extra space O(h).
void display(Node* root, int space = 0) {
    if (root == NULL) {
        return;
    }

    space += 5;

    display(root->right, space);

    cout << endl;

    for (int i = 5; i < space; i++) {
        cout << " ";
    }

    cout << YELLOW << root->data << RESET << endl;

    display(root->left, space);
}

// Displays the current tree.
// Parameter: root.
// Return: nothing.
// Time: O(n).
void showTree(Node* root) {
    cout << "\nUpdated BST (sideways):\n";

    if (root == NULL) {
        cout << "Tree is empty.\n";
    }
    else {
        display(root);
    }
}

// Releases all allocated nodes.
// Parameter: root.
// Return: nothing.
// Time: O(n), extra space O(h).
void freeTree(Node* root) {
    if (root == NULL) {
        return;
    }

    freeTree(root->left);
    freeTree(root->right);

    delete root;
}

// Main function of BST module.
// Handles insertion, deletion, searching, minimum, maximum and display.
// Time: Depends on the selected operation.
int main() {
    Node* root = NULL;

    int choice, value;

    while (true) {
        cout << "\n===== SET USING BST =====\n";
        cout << "1. Insert\n";
        cout << "2. Delete\n";
        cout << "3. Search\n";
        cout << "4. Find Minimum\n";
        cout << "5. Find Maximum\n";
        cout << "6. Display\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 0) {
            freeTree(root);
            cout << GREEN << "Exiting BST!" << RESET << endl;
            break;
        }

        switch (choice) {

            case 1: {
                cout << "Enter value: ";
                cin >> value;

                bool inserted = false;
                root = insert(root, value, inserted);

                if (inserted) {
                    cout << GREEN << "Value inserted successfully!" << RESET << endl;
                    cout << "Time Complexity: O(log n) average, O(n) worst\n";
                }
                else {
                    cout << RED << "Duplicate value! Not inserted." << RESET << endl;
                    cout << "Time Complexity: O(log n) average, O(n) worst\n";
                }

                cout << "Space Complexity: O(h) recursive space\n";
                showTree(root);
                break;
            }

            case 2: {
                cout << "Enter value to delete: ";
                cin >> value;

                bool deleted = false;
                root = deleteNode(root, value, deleted);

                if (deleted) {
                    cout << GREEN << "Value deleted successfully!" << RESET << endl;
                }
                else {
                    cout << RED << "Value not found!" << RESET << endl;
                }

                cout << "Time Complexity: O(log n) average, O(n) worst\n";
                cout << "Space Complexity: O(h) recursive space\n";
                showTree(root);
                break;
            }

            case 3: {
                cout << "Enter value to search: ";
                cin >> value;

                if (search(root, value)) {
                    cout << GREEN << "Value found!" << RESET << endl;
                }
                else {
                    cout << RED << "Value not found!" << RESET << endl;
                }

                cout << "Time Complexity: O(log n) average, O(n) worst\n";
                cout << "Space Complexity: O(h) recursive space\n";
                showTree(root);
                break;
            }

            case 4: {
                Node* temp = findMin(root);

                if (temp == NULL) {
                    cout << RED << "Set is empty!" << RESET << endl;
                }
                else {
                    cout << GREEN << "Minimum value: "
                         << temp->data << RESET << endl;
                }

                cout << "Time Complexity: O(h)\n";
                cout << "Space Complexity: O(h) recursive space\n";
                showTree(root);
                break;
            }

            case 5: {
                Node* temp = findMax(root);

                if (temp == NULL) {
                    cout << RED << "Set is empty!" << RESET << endl;
                }
                else {
                    cout << GREEN << "Maximum value: "
                         << temp->data << RESET << endl;
                }

                cout << "Time Complexity: O(h)\n";
                cout << "Space Complexity: O(h) recursive space\n";
                showTree(root);
                break;
            }

            case 6:
                showTree(root);
                cout << "Time Complexity: O(n)\n";
                cout << "Space Complexity: O(h) recursive space\n";
                break;

            default:
                cout << RED << "Invalid choice!" << RESET << endl;
        }
    }

    return 0;
}
