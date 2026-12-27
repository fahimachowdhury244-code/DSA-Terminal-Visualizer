
#include <bits/stdc++.h>
using namespace std;

// MODULE 1: STATIC ARRAY
namespace StaticArrayModule {
    #define main run
    #include ".vscode/static_array.cpp"
    #undef main
}

// MODULE 2: DYNAMIC ARRAY
namespace DynamicArrayModule {
    #define main run
    #include ".vscode/Dynamic_Array.cpp"
    #undef main
}

// MODULE 3: STACK AND QUEUE
namespace StackQueueModule {
    #define main run
    #include ".vscode/stack_queue.cpp"
    #undef main
}

// MODULE 4: SINGLY LINKED LIST
namespace LinkedListModule {
    #define main run
    #include ".vscode/linked_list.cpp"
    #undef main
}

// MODULE 5: SET USING BST
namespace BSTModule {
    #define main run
    #include ".vscode/bst.cpp"
    #undef main
}

// MODULE 6: PRIORITY QUEUE USING BINARY HEAP
namespace HeapModule {
    #define main run
    #include ".vscode/heap.cpp"
    #undef main
}

// MODULE 7: EXPRESSION TOKENIZER
namespace TokenizerModule {
    #define main run
    #include ".vscode/tokenizer.cpp"
    #undef main
}

// MODULE 8: INFIX TO POSTFIX
namespace InfixModule {
    #define main run
    #include ".vscode/infix_to_postfix.cpp"
    #undef main
}

// MODULE 9: POSTFIX EVALUATION
namespace PostfixModule {
    #define main run
    #include ".vscode/postfix_evaluation.cpp"
    #undef main
}

// MAIN MENU
int main() {
    int choice;

    while (true) {
        cout << "\n";
        cout << "========================================\n";
        cout << "       DSA TERMINAL VISUALIZER\n";
        cout << "========================================\n";

        cout << "1. Static Array\n";
        cout << "2. Dynamic Array\n";
        cout << "3. Stack and Queue\n";
        cout << "4. Singly Linked List\n";
        cout << "5. Set using BST\n";
        cout << "6. Priority Queue using Binary Heap\n";
        cout << "7. Expression Tokenizer\n";
        cout << "8. Infix to Postfix Conversion\n";
        cout << "9. Postfix Evaluation\n";
        cout << "0. Exit\n";

        cout << "----------------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                StaticArrayModule::run();
                break;

            case 2:
                DynamicArrayModule::run();
                break;

            case 3:
                StackQueueModule::run();
                break;

            case 4:
                LinkedListModule::run();
                break;

            case 5:
                BSTModule::run();
                break;

            case 6:
                HeapModule::run();
                break;

            case 7:
                TokenizerModule::run();
                break;

            case 8:
                InfixModule::run();
                break;

            case 9:
                PostfixModule::run();
                break;

            case 0:
                cout << "\nThank you for using DSA Terminal Visualizer!\n";
                return 0;

            default:
                cout << "Invalid choice! Please try again.\n";
        }
    }

    return 0;
}
