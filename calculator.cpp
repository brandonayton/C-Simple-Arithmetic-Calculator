/*
Author: Brandon Ayton
Date: 10-1-2025
Description: A simple calculator program that demonstrates basic C++ concepts
including variables, functions, loops, conditionals, and file operations.
*/

#include <iostream>
#include <fstream>   // For file operations
#include <string>    // For string type
using namespace std;

// Function to display the main menu
void showMenu() {
    cout << "\n=== SIMPLE CALCULATOR ===" << endl;
    cout << "1. Add two numbers" << endl;
    cout << "2. Subtract two numbers" << endl;
    cout << "3. Multiply two numbers" << endl;
    cout << "4. Divide two numbers" << endl;
    cout << "5. Show calculation history" << endl;
    cout << "6. Exit" << endl;
    cout << "Choose an option (1-6): ";
}

// Function to add two numbers
double addNumbers(double num1, double num2) {
    return num1 + num2;
}

// Function to subtract two numbers
double subtractNumbers(double num1, double num2) {
    return num1 - num2;
}

// Function to multiply two numbers
double multiplyNumbers(double num1, double num2) {
    return num1 * num2;
}

// Function to divide two numbers
double divideNumbers(double num1, double num2) {
    // Check for division by zero
    if (num2 == 0) {
        throw runtime_error("Error: Cannot divide by zero!");
    }
    return num1 / num2;
}

// Function to save calculation to file
void saveToFile(string operation, double num1, double num2, double result) {
    ofstream file("calculator_history.txt", ios::app);  // Open file in append mode
    
    if (file.is_open()) {
        file << num1 << " " << operation << " " << num2 << " = " << result << endl;
        file.close();
        cout << "Calculation saved to file!" << endl;
    } else {
        cout << "Could not open file for saving." << endl;
    }
}

// Function to show calculation history from file
void showHistory() {
    ifstream file("calculator_history.txt");  // Open file for reading
    
    cout << "\n=== CALCULATION HISTORY ===" << endl;
    
    if (file.is_open()) {
        string line;
        int count = 1;
        
        // Read each line from the file
        while (getline(file, line)) {
            cout << count << ". " << line << endl;
            count++;
        }
        
        file.close();
        
        if (count == 1) {
            cout << "No calculations in history yet." << endl;
        }
    } else {
        cout << "No history file found. Perform some calculations first!" << endl;
    }
}

// Main function where program execution begins
int main() {
    int choice;
    double number1, number2, result;
    
    cout << "Welcome to the Simple Calculator!" << endl;
    cout << "This program demonstrates basic C++ programming concepts." << endl;
    
    // Main program loop - runs until user chooses to exit
    do {
        showMenu();          // Display the menu
        cin >> choice;       // Get user's choice
        
        // Process user's choice using switch statement
        switch (choice) {
            case 1: // Addition
                cout << "Enter first number: ";
                cin >> number1;
                cout << "Enter second number: ";
                cin >> number2;
                result = addNumbers(number1, number2);
                cout << "Result: " << number1 << " + " << number2 << " = " << result << endl;
                saveToFile("+", number1, number2, result);
                break;
                
            case 2: // Subtraction
                cout << "Enter first number: ";
                cin >> number1;
                cout << "Enter second number: ";
                cin >> number2;
                result = subtractNumbers(number1, number2);
                cout << "Result: " << number1 << " - " << number2 << " = " << result << endl;
                saveToFile("-", number1, number2, result);
                break;
                
            case 3: // Multiplication
                cout << "Enter first number: ";
                cin >> number1;
                cout << "Enter second number: ";
                cin >> number2;
                result = multiplyNumbers(number1, number2);
                cout << "Result: " << number1 << " * " << number2 << " = " << result << endl;
                saveToFile("*", number1, number2, result);
                break;
                
            case 4: // Division
                cout << "Enter first number: ";
                cin >> number1;
                cout << "Enter second number: ";
                cin >> number2;
                try {
                    result = divideNumbers(number1, number2);
                    cout << "Result: " << number1 << " / " << number2 << " = " << result << endl;
                    saveToFile("/", number1, number2, result);
                } catch (runtime_error& e) {
                    cout << e.what() << endl;
                }
                break;
                
            case 5: // Show history
                showHistory();
                break;
                
            case 6: // Exit
                cout << "Thank you for using the calculator! Goodbye!" << endl;
                break;
                
            default: // Invalid choice
                cout << "Invalid choice! Please enter a number between 1-6." << endl;
        }
        
        cout << endl; // Add blank line for readability
        
    } while (choice != 6); // Continue until user chooses to exit
    
    return 0; // Program ended successfully
}
