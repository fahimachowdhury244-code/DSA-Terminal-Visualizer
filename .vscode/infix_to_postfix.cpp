
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

const char* GREEN = "\033[32m";
const char* RED = "\033[31m";
const char* YELLOW = "\033[33m";
const char* RESET = "\033[0m";

char stackArray[100];
int top = -1;

// Checks whether the given character is an operator.
// Parameter: ch - character to check.
// Return: true if it is an operator, otherwise false.
// Time Complexity: O(1).
bool isOperator(char ch) {
    return ch == '+' || ch == '-' ||
           ch == '*' || ch == '/' || ch == '^';
}

// Returns the priority of an operator.
// Parameter: ch - operator character.
// Return: operator precedence value.
// Time Complexity: O(1).
int precedence(char ch) {
    if (ch == '^') return 3;
    if (ch == '*' || ch == '/') return 2;
    if (ch == '+' || ch == '-') return 1;

    return 0;
}

// Adds an operator to the stack.
// Parameter: ch - operator to insert.
// Return: Nothing.
// Time Complexity: O(1).
void push(char ch) {
    stackArray[++top] = ch;
}

// Removes and returns the top operator from the stack.
// Parameter: None.
// Return: Removed character.
// Time Complexity: O(1).
char pop() {
    return stackArray[top--];
}

// Converts an infix expression into postfix expression.
// Parameters: infix - original expression, postfix - converted expression.
// Return: true if conversion is successful, otherwise false.
// Time Complexity: O(n), Space Complexity: O(n).
bool convert(string infix, string &postfix) {
    top = -1;
    postfix = "";

    bool expectOperand = true;
    bool hasToken = false;

    for (int i = 0; i < (int)infix.length(); i++) {
        char ch = infix[i];

        if (isspace(ch)) {
            continue;
        }

        if (isalnum(ch)) {
            if (!expectOperand) {
                return false;
            }

            while (i < (int)infix.length() && isalnum(infix[i])) {
                postfix += infix[i];
                i++;
            }

            postfix += ' ';
            i--;
            expectOperand = false;
            hasToken = true;
        }

        else if (ch == '(') {
            if (!expectOperand) {
                return false;
            }

            push(ch);
        }

        else if (ch == ')') {
            if (expectOperand) {
                return false;
            }

            bool foundOpening = false;

            while (top != -1) {
                if (stackArray[top] == '(') {
                    pop();
                    foundOpening = true;
                    break;
                }

                postfix += pop();
                postfix += ' ';
            }

            if (!foundOpening) {
                return false;
            }
        }

        else if (isOperator(ch)) {
            if (expectOperand) {
                return false;
            }

            while (top != -1 && stackArray[top] != '(' &&
                   (precedence(stackArray[top]) > precedence(ch) ||
                   (precedence(stackArray[top]) == precedence(ch) && ch != '^'))) {
                postfix += pop();
                postfix += ' ';
            }

            push(ch);
            expectOperand = true;
        }

        else {
            return false;
        }
    }

    if (!hasToken || expectOperand) {
        return false;
    }

    while (top != -1) {
        if (stackArray[top] == '(') {
            return false;
        }

        postfix += pop();
        postfix += ' ';
    }

    if (!postfix.empty()) {
        postfix.pop_back();
    }

    return true;
}

// Main function of Infix to Postfix module.
// Takes an infix expression and displays its postfix conversion.
// Time Complexity: O(n).
int main() {
    string infix, postfix;

    cout << "\n===== INFIX TO POSTFIX =====\n";
    cout << "Enter infix expression: ";

    cin.ignore();
    getline(cin, infix);

    if (convert(infix, postfix)) {
        cout << GREEN << "\nConversion Successful!\n" << RESET;
        cout << "Infix Expression: " << infix << endl;
        cout << "Postfix Expression: " << postfix << endl;
        cout << YELLOW << "Time Complexity: O(n)\n" << RESET;
        cout << YELLOW << "Space Complexity: O(n)\n" << RESET;
    }
    else {
        cout << RED << "\nInvalid or Incomplete Expression!\n" << RESET;
    }

    return 0;
}
