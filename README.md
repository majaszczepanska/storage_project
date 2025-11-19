📦 C++ Inventory Management System (Console Application)

This C++ program implements a simple inventory management system designed to run within the console. It allows users to manage a stock of products, including adding, viewing, updating, deleting items, and generating a summary report.

✨ Features

🛒 Inventory Management

    Add Product: Allows adding new products with a name, quantity, and unit price. Includes a check to prevent adding duplicate product names.

    View All Products: Displays a numbered list of all products, showing the name, quantity, unit price, and total calculated value (Quantity × Price).

    Update Product: Allows editing the quantity or unit price of an existing product by its index number.

    Delete Product: Allows removing a product from the inventory by its index number, shifting subsequent items to maintain the array structure.

    Generate Report: Calculates and displays a summary, including the total number of distinct products, the total value of the entire stock, and the product with the highest total value.

🛡️ Input Validation

    Includes robust validation functions (getValidatedInt and getValidatedFloat) to ensure the user inputs correct integer or floating-point numbers, preventing common runtime errors from bad input.

🛠️ Technologies Used

    C++: The core programming language.

    Standard Library (iostream, string, cctype): Used for console input/output, string manipulation, and locale settings.

🚀 How to Compile and Run

    Prerequisites: You need a C++ compiler (like GCC or Clang) installed on your system.

    Compile: Compile the source code (e.g., assuming the file is named inventory.cpp):
    Bash

g++ inventory.cpp -o inventory

Run: Execute the compiled program from your terminal:
Bash

    ./inventory

    The program will then display the main menu and prompt for input.

⚙️ Implementation Details

Data Structure

The inventory data is stored using parallel arrays, capable of holding up to 100 products:

    productNames[100] (string)

    quantities[100] (integer)

    prices[100] (float)

    counterOfElements (integer) tracks the current number of items stored.

Core Functions

    getValidatedInt(string prompt) and getValidatedFloat(string prompt): These functions are crucial for error handling. They continuously prompt the user until a valid number of the required type is entered, clearing the input buffer (cin.clear(), cin.ignore()) after an error.

    Main Loop (while (option != 6)): The program operates through a menu-driven loop controlled by a switch statement, responding to the user's selected option (1-6).

    Product Removal: Deleting an element from the arrays involves an efficient method where all elements following the deleted index are shifted one position forward in a loop, and counterOfElements is decremented.