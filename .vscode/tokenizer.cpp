
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

const char* GREEN = "\033[32m";
const char* RED = "\033[31m";
const char* YELLOW = "\033[33m";
const char* RESET = "\033[0m";

string tokens[100];
int tokenCount = 0;

// Checks whether a character is an operator.
// Parameter: character.
// Return: true or false.
// Time: O(1).
bool isOperator(char ch) {
    return ch == '+' || ch == '-' ||
           ch == '*' || ch == '/' || ch == '^';
}

// Checks whether a character is allowed.
// Parameter: character.
// Return: true or false.
// Time: O(1).
bool isValidCharacter(char ch) {
    return isdigit(ch) || isOperator(ch) ||
           ch == '(' || ch == ')' || isspace(ch) ||
           ch == '.';
}

// Separates an expression into tokens.
// Parameter: expression.
// Return: true if valid, otherwise false.
// Time: O(n).
bool tokenize(string expression) {
    tokenCount = 0;

    int i = 0;
    int length = expression.length();

    while (i < length) {

        if (isspace(expression[i])) {
            i++;
            continue;
        }

        if (!isValidCharacter(expression[i])) {
            cout << RED << "Invalid character: "
                 << expression[i] << RESET << endl;
            return false;
        }

        if (tokenCount >= 100) {
            cout << RED << "Too many tokens!" << RESET << endl;
            return false;
        }

        // Read a number.
        if (isdigit(expression[i]) || expression[i] == '.') {
            string number = "";
            bool hasDot = false;

            while (i < length &&
                   (isdigit(expression[i]) || expression[i] == '.')) {

                if (expression[i] == '.') {
                    if (hasDot) {
                        cout << RED << "Invalid number!" << RESET << endl;
                        return false;
                    }

                    hasDot = true;
                }

                number += expression[i];
                i++;
            }

            if (number == ".") {
                cout << RED << "Invalid number!" << RESET << endl;
                return false;
            }

            tokens[tokenCount] = number;
            tokenCount++;
        }

        // Read an operator or parenthesis.
        else {
            tokens[tokenCount] = expression[i];
            tokenCount++;
            i++;
        }
    }

    return true;
}

// Displays all tokens.
// Parameter: none.
// Return: nothing.
// Time: O(n).
void displayTokens() {
    cout << YELLOW << "\nTokens:\n" << RESET;

    for (int i = 0; i < tokenCount; i++) {
        cout << "[" << i + 1 << "] "
             << tokens[i] << endl;
    }
}

// Main program.
int main() {
    string expression;

    cout << "===== EXPRESSION TOKENIZER =====\n";
    cout << "Enter an expression: ";

    cin.ignore();
    getline(cin, expression);

    if (tokenize(expression)) {
        cout << GREEN << "\nTokenization successful!" << RESET << endl;

        displayTokens();

        cout << "\nExplanation: The expression was separated "
             << "into numbers, operators and parentheses." << endl;

        cout << "Time Complexity: O(n)" << endl;
        cout << "Space Complexity: O(n)" << endl;
    }
    else {
        cout << RED << "\nTokenization failed!" << RESET << endl;
        cout << "Time Complexity: O(n)" << endl;
        cout << "Space Complexity: O(n)" << endl;
    }

    return 0;
}
