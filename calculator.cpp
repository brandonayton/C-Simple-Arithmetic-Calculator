/*
Author: Brandon Ayton
Date: 10-1-2025
Description: A simple calculator program with input validation that demonstrates
basic C++ concepts including variables, functions, loops, conditionals, and file operations.
*/

#include <iostream>
#include <fstream>   // For file operations
#include <string>    // For string type
#include <limits>    // For input validation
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

// Function to get a valid number from user
double getValidNumber(string prompt) {
    double number;

    while (true) {
        cout << prompt;
        cin >> number;

        // Check if input failed (user entered text instead of number)
        if (cin.fail()) {
            cout << "Invalid input! Please enter a valid number." << endl;
            cin.clear(); // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear any extra input
            return number;
        }
    }
}

// Function to get a valid menu choice
int getValidMenuChoice() {
    int choice;

    while (true) {
        cin >> choice;

        if (cin.fail()) {
            cout << "Invalid input! Please enter a number between 1-6: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else if (choice < 1 || choice > 6) {
            cout << "Please enter a number between 1-6: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }
    }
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
    }
    else {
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
    }
    else {
        cout << "No history file found. Perform some calculations first!" << endl;
    }
}

// Function to ask user if they want to continue
bool askToContinue() {
    char response;

    while (true) {
        cout << "\nPress 'y' to return to menu or 'n' to exit: ";
        cin >> response;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (response == 'y' || response == 'Y') {
            return true;
        }
        else if (response == 'n' || response == 'N') {
            return false;
        }
        else {
            cout << "Invalid input! Please enter 'y' for yes or 'n' for no." << endl;
        }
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
        choice = getValidMenuChoice(); // Get valid user choice

        // Process user's choice using switch statement
        switch (choice) {
        case 1: // Addition
            number1 = getValidNumber("Enter first number: ");
            number2 = getValidNumber("Enter second number: ");
            result = addNumbers(number1, number2);
            cout << "Result: " << number1 << " + " << number2 << " = " << result << endl;
            saveToFile("+", number1, number2, result);
            break;

        case 2: // Subtraction
            number1 = getValidNumber("Enter first number: ");
            number2 = getValidNumber("Enter second number: ");
            result = subtractNumbers(number1, number2);
            cout << "Result: " << number1 << " - " << number2 << " = " << result << endl;
            saveToFile("-", number1, number2, result);
            break;

        case 3: // Multiplication
            number1 = getValidNumber("Enter first number: ");
            number2 = getValidNumber("Enter second number: ");
            result = multiplyNumbers(number1, number2);
            cout << "Result: " << number1 << " * " << number2 << " = " << result << endl;
            saveToFile("*", number1, number2, result);
            break;

        case 4: // Division
            number1 = getValidNumber("Enter first number: ");
            number2 = getValidNumber("Enter second number: ");
            try {
                result = divideNumbers(number1, number2);
                cout << "Result: " << number1 << " / " << number2 << " = " << result << endl;
                saveToFile("/", number1, number2, result);
            }
            catch (runtime_error& e) {
                cout << e.what() << endl;
            }
            break;

        case 5: // Show history
            showHistory();
            break;

        case 6: // Exit
            cout << "Thank you for using the calculator! Goodbye!" << endl;
            break;
        }

        // Ask if user wants to continue (unless they chose exit)
        if (choice != 6 && !askToContinue()) {
            choice = 6; // Set choice to exit if user doesn't want to continue
            cout << "Thank you for using the calculator! Goodbye!" << endl;
        }

    } while (choice != 6); // Continue until user chooses to exit

    return 0; // Program ended successfully
}
