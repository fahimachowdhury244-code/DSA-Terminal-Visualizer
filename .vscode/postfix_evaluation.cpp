
#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>
#include <cmath>
using namespace std;

const string GREEN = "\033[32m";
const string RED = "\033[31m";
const string YELLOW = "\033[33m";
const string RESET = "\033[0m";

double st[100];
int top = -1;

// Checks whether a token is a number.
// Parameter: token - string to check.
// Return: true if it is a number, otherwise false.
// Time Complexity: O(n).
bool isNumber(string token) {
    char *end;
    strtod(token.c_str(), &end);
    return end != token.c_str() && *end == '\0';
}

// Displays the current stack.
// Parameter: None.
// Return: Nothing.
// Time Complexity: O(n), Space Complexity: O(1).
void displayStack() {
    cout << "Stack: ";

    if (top == -1) {
        cout << "Empty";
    }

    for (int i = 0; i <= top; i++) {
        cout << st[i] << " ";
    }

    cout << endl;
}

// Evaluates a postfix expression using a stack.
// Parameter: expression - postfix expression to evaluate.
// Return: true if evaluation is successful, otherwise false.
// Time Complexity: O(n), Space Complexity: O(n).
bool evaluate(string expression) {
    stringstream ss(expression);
    string token;

    top = -1;

    while (ss >> token) {

        // If token is a number, push it into the stack.
        if (isNumber(token)) {
            st[++top] = stod(token);

            cout << GREEN << "Push: " << token << RESET << endl;
            displayStack();
        }

        // If token is an operator, perform the operation.
        else if (token == "+" || token == "-" ||
                 token == "*" || token == "/" || token == "^") {

            if (top < 1) {
                cout << RED << "Error: Not enough operands!" << RESET << endl;
                return false;
            }

            double right = st[top--];
            double left = st[top--];
            double result;

            if (token == "+")
                result = left + right;
            else if (token == "-")
                result = left - right;
            else if (token == "*")
                result = left * right;
            else if (token == "/") {
                if (right == 0) {
                    cout << RED << "Error: Division by zero!" << RESET << endl;
                    return false;
                }
                result = left / right;
            }
            else
                result = pow(left, right);

            st[++top] = result;

            cout << YELLOW << "Operation: "
                 << left << " " << token << " " << right
                 << " = " << result << RESET << endl;

            displayStack();
        }
        else {
            cout << RED << "Invalid token: " << token << RESET << endl;
            return false;
        }
    }

    if (top != 0) {
        cout << RED << "Error: Invalid postfix expression!" << RESET << endl;
        return false;
    }

    cout << GREEN << "\nFinal Answer: " << st[top] << RESET << endl;
    return true;
}

// Main function of Postfix Evaluation module.
// Takes a postfix expression and displays its evaluation.
// Time Complexity: O(n), Space Complexity: O(n).
int main() {
    string expression;

    cout << "===== POSTFIX EVALUATION =====" << endl;
    cout << "Enter postfix expression with spaces: ";

    cin.ignore();
    getline(cin, expression);

    if (evaluate(expression)) {
        cout << "\nExplanation: Numbers were pushed into the stack, "
             << "and operators used the top two numbers." << endl;
    }

    cout << "Time Complexity: O(n)" << endl;
    cout << "Space Complexity: O(n)" << endl;

    return 0;
}
