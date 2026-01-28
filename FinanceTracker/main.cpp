#include <iomanip>
#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <limits>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>

using namespace std;


const string FILENAME="transactions.csv";


class Transaction {

//Creating a private blueprint to store information safely.
private: 
int id;             //A unique identifier for the transaction.
string date;        //The date of the transaction, e.g., "YYYY-MM-DD".
string type;        // The type: "income" or "expense".
double amount;      // The monetary value of the transaction.
string category;    // User-defined category, e.g., "Salary", "Groceries".
string description; // A brief description for context.

//Creating a way to input the data entries and show them publicly as view-only.
public:
//constructor to input all the entries. Make sure the name of the constructor is same as the class.
Transaction(int id, const string& date, const string& type, double amount, const string& category, const string& description)
       : id(id), date(date), type(type), amount(amount), category(category), description(description){
       }

//functions to show the entries(getter method).
int getID() const{return id;}
const string& getDate() const{ return date; }
const string& getType() const{ return type; }
double getAmount() const{ return amount; } 
const string& getCategory() const{ return category; }
const string& getDescription() const{ return description; }
    
// The display() method prints all transaction details to the console.
// This format is what i have used, but you can change it to whatever you like.
void display() const {
        cout << "------------------------------------------" << endl;
        cout << "Transaction ID: " << getID() << endl;
        cout << "Date:           " << getDate() << endl;
        cout << "Type:           " << getType() << endl;
        // Use std::fixed and std::setprecision to format the amount as currency.
        cout << "Amount:         Rupees " << fixed << setprecision(2) << getAmount() << endl;
        cout << "Category:       " << getCategory() << endl;
        cout << "Description:    " << getDescription() << endl;
        cout << "------------------------------------------" << endl;
    }

    void setDate(const string& newDate) {
        date = newDate;
    }

    void setAmount(double newAmount) {
        amount = newAmount;
    }

    void setCategory(const string& newCategory) {
        category = newCategory;
    }

    void setDescription(const string& newDescription) {
        description = newDescription;
    }
};

// The TransactionManager class is responsible for handling all operations
// related to the collection of transactions. It encapsulates the logic for
// adding, viewing, and eventually saving/loading them.

class TransactionManager{
 private:
 vector <Transaction> transactions ;
 int nextID;

 public:
 TransactionManager(): nextID(1){
    //a way to assign unique ID's to each transaction automatically without any manual intereference
 }
 void addTransaction(const string& date, const string& type, double amount, const string& category, const string& description){
    Transaction newTransaction(nextID, date, type, amount, category, description);
    transactions.push_back(newTransaction);
    nextID++;
 }
 void viewAllTransactions() const {
        // First, it's good practice to handle the case where there's nothing to show.
        // The empty() method of a vector returns true if it contains no elements.
        if (transactions.empty()) {
            cout << "\nNo transactions to display.\n" << endl;
            return; // Exit the method early.
        }

        cout << "\n========== All Transactions ==========" << endl;
        // Here we use the modern C++ range-based for loop.
        // For each 'transaction' object inside our 'transactions' vector...
        for (const auto& transaction : transactions) {
            // ...we call that object's own display() method.
            // This is great design: the manager manages the list,
            // and the transaction knows how to display itself.
            transaction.display();
        }
        cout << "========== End of List ===========\n" << endl;
    }

    void saveToFile(const string& filename) const {

        ofstream outputFile(filename);

    if (!outputFile.is_open()) {
            // Using cerr for error messages. It's the standard stream for reporting errors.
            cerr << "Error: Could not open the file for writing: " << filename << endl;
            // If we can't open the file, there's nothing more to do in this function, so we exit early.
            return;
        }

        for (const auto& transaction : transactions) {
            
            // We separate each piece of data with a comma to create the CSV format.
            outputFile << transaction.getID() << ","
                       << transaction.getDate() << ","
                       << transaction.getType() << ","
                       << transaction.getAmount() << ","
                       << transaction.getCategory() << ","
                       << transaction.getDescription() 
                       << endl;
        }
    }

    void loadFromFile(const string& filename) {
        ifstream inputFile(filename);
        int maxId = 0; // A variable to keep track of the highest ID found in the file.

        if (inputFile.is_open()) {
            string line;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                string idStr, date, type, amountStr, category, description;
               if (getline(ss, idStr, ',')&&
                getline(ss, date, ',')&&
                getline(ss, type, ',')&&
                getline(ss, amountStr, ',')&&
                getline(ss, category, ',')&&
                getline(ss, description)){
                    try {
                        // 1. Convert string values to their proper numeric types.
                        int id = stoi(idStr);
                        double amount = stod(amountStr);

                        // 2. Use the parsed and converted data to construct a Transaction object.
                        Transaction transaction(id, date, type, amount, category, description);

                        // 3. Add the newly "rehydrated" object to the manager's vector.
                        transactions.push_back(transaction);
                        maxId = max(maxId, id); //max returns the larger of the two values.

                    } 
                    catch (const invalid_argument& e) {
                        // This catch block handles errors from stoi/stod if the data is not a valid number.
                        cerr << "Warning: Skipping corrupted line (invalid number format): " << line <<endl;
                    } catch (const out_of_range& e) {
                        // This catch block handles numbers that are too large to fit in int/double.
                        cerr << "Warning: Skipping corrupted line (number out of range): " << line <<endl;
                    }
                }
            }

        }
        // After the loop has finished, set the nextId to be one greater than the highest ID found.
        // This ensures new transactions will have a unique ID.
        nextID = maxId + 1;
    }
    void generateSummary() const {
        if (transactions.empty()) {
            cout << "\nNo transactions available to generate a summary. Please add some first.\n";
            return;
        }

        double totalIncome = 0.0;
        double totalExpenses = 0.0;
        for (const auto& transaction : transactions) {
           if (transaction.getType() == "income") {
                totalIncome += transaction.getAmount();
            }
            else if (transaction.getType() == "expense") {
                totalExpenses += transaction.getAmount();
            }

        }
        double netBalance = totalIncome - totalExpenses;
        cout << "\n\n--- Financial Summary ---\n";
        
        // Set the output stream manipulators for currency formatting.
        // std::fixed: Use decimal notation (e.g., 123.45).
        // std::setprecision(2): Show exactly two digits after the decimal point.
        // These settings are "sticky" and will apply to all subsequent cout statements.
        cout << fixed << setprecision(2);

        cout << "Total Income:    Rupees " << totalIncome << endl;
        cout << "Total Expenses:  Rupees " << totalExpenses << endl;
        cout << "-------------------------" << endl;
        cout << "Net Balance:     Rupees " << netBalance << endl;
        cout << "-------------------------\n" << endl;
    }

    std::vector<Transaction>::iterator findTransactionById(int id) {
        // We use a range-based for loop with an explicit iterator for clarity.
        // `auto` deduces the type of `it` to be `std::vector<Transaction>::iterator`.
        for (auto it = transactions.begin(); it != transactions.end(); ++it) {
            // `it` is an iterator (like a pointer). We use the arrow operator `->`
            // to access the members of the Transaction object it points to.
            if (it->getID() == id) {
                // Found it! Return the iterator pointing to this exact location.
                return it;
            }
        }
        // If the loop completes without finding a match, we return the 'end' iterator.
        // This is the standard C++ convention for "not found".
        return transactions.end();
    }

    void deleteTransaction(const std::string& filename) {
        int idToDelete = 0;
        cout << "\nEnter the ID of the transaction to delete: ";
        cin >> idToDelete;

        // Basic input validation
        if (cin.fail()) {
            cout << "[Error] Invalid ID. Please enter a number.\n";
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return;
        }

        // Use our helper to find the transaction
        auto it = findTransactionById(idToDelete);

        // Check if the transaction was found
        if (it != transactions.end()) {
            // If found, display it and ask for confirmation
            cout << "\nTransaction found:\n";
            it->display(); // Show the user what they are about to delete

            char confirmation;
            cout << "\nAre you sure you want to delete this transaction? (y/n): ";
            cin >> confirmation;

            if (confirmation == 'y' || confirmation == 'Y') {
                // Execute the deletion using the iterator
                transactions.erase(it);

                // IMPORTANT: Save the changes immediately.
                // This ensures data integrity. If the program crashed before a normal exit,
                // the deletion would be lost. This makes the action atomic.
                saveToFile(filename);

                cout << "Transaction deleted successfully.\n";
            } else {
                cout << "Deletion cancelled.\n";
            }
        } else {
            // If the iterator is equal to end(), the ID was not found
            cout << "Transaction with ID " << idToDelete << " not found.\n";
        }
    }

    void editTransaction(const std::string& filename) {
        int idToEdit = 0;
        cout << "\nEnter the ID of the transaction to edit: ";
        cin >> idToEdit;

        // Basic input validation
        if (cin.fail()) {
            cout << "[Error] Invalid ID. Please enter a number.\n";
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return;
        }
        
        // Clear the rest of the line in case the user entered extra characters
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        // Use our helper to find the transaction. The non-const iterator 'it'
        // is the key that allows us to modify the object in place.
        auto it = findTransactionById(idToEdit);

        if (it != transactions.end()) {
            // Transaction found, display its current state
            cout << "\nCurrent transaction details:\n";
            it->display();

            // Present the edit sub-menu
            cout << "\nWhich field would you like to edit?\n";
            cout << "1. Date\n";
            cout << "2. Amount\n";
            cout << "3. Category\n";
            cout << "4. Description\n";
            cout << "0. Cancel\n";
            cout << "Enter your choice: ";

            int fieldChoice;
            cin >> fieldChoice;
            
            // Input validation for the choice
             if (cin.fail()) {
                cout << "[Error] Invalid choice. Please enter a number.\n";
                cin.clear();
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return;
            }
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            // Use a switch to handle which field to update
            switch (fieldChoice) {
                case 1: {
                    string newDate;
                    cout << "Enter new date (YYYY-MM-DD): ";
                    getline(cin, newDate);
                    it->setDate(newDate);
                    break;
                }
                case 2: {
                    double newAmount;
                    cout << "Enter new amount: ";
                    cin >> newAmount;
                    if (std::cin.fail()) {
                         cout << "[Error] Invalid amount.\n";
                         cin.clear();
                         cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                         return; // Exit on bad input
                    }
                    it->setAmount(newAmount);
                    break;
                }
                case 3: {
                    string newCategory;
                    cout << "Enter new category: ";
                    std::getline(std::cin, newCategory);
                    it->setCategory(newCategory);
                    break;
                }
                case 4: {
                    string newDescription;
                    cout << "Enter new description: ";
                    std::getline(std::cin, newDescription);
                    it->setDescription(newDescription);
                    break;
                }
                case 0:
                    cout << "Edit cancelled.\n";
                    return; // Exit without saving
                default:
                    cout << "Invalid field choice. Edit cancelled.\n";
                    return; // Exit without saving
            }

            // If we're here, an edit was made. Save immediately.
            saveToFile(filename);
            cout << "Transaction updated successfully.\n";

        } else {
            cout << "Transaction with ID " << idToEdit << " not found.\n";
        }
    }

    void viewByCategory(const string& category) const {
        cout << "\n--- Transactions in Category: " << category << " ---\n";
        
        bool foundOne = false; // A flag to track if we find at least one match.

        // Use a modern, range-based for loop to iterate through all transactions.
        // `const auto&` is used for safe, efficient, read-only access.
        for (const auto& transaction : transactions) {
            // Use the getter to retrieve the category and compare it to the parameter.
            if (transaction.getCategory() == category) {
                // If it's a match, display the transaction's details.
                transaction.display();
                foundOne = true; // Set the flag to true since we found a result.
            }
        }

        // After the loop, if our flag is still false, it means no matches were found.
        // We should provide clear feedback to the user in this case.
        if (!foundOne) {
            cout << "No transactions found for this category.\n";
        }
        cout << "-------------------------------------------\n";
    }

    void viewByDateRange(const std::string& startDate, const std::string& endDate) const {
        cout << "\n--- Transactions from " << startDate << " to " << endDate << " ---\n";

        // We use the same 'foundOne' flag pattern for excellent user feedback.
        bool foundOne = false;

        // The range-based for loop is our tool for iterating through all transactions.
        for (const auto& transaction : transactions) {
            
            // This is the core logic. We check if the transaction's date is
            // greater than or equal to the start date AND less than or equal to the end date.
            if (transaction.getDate() >= startDate && transaction.getDate() <= endDate) {
                // If the condition is met, we reuse the display() method.
                transaction.display();
                foundOne = true; // Set the flag because we found a match.
            }
        }

        // After the loop, if the flag is still false, no transactions were in the range.
        if (!foundOne) {
            cout << "No transactions found in this date range.\n";
        }
        cout << "---------------------------------------------------\n";
    }

};

void displayMenu(){
    cout << "\n===== Personal Finance Tracker =====\n";
    cout << "1. Add Transaction\n";
    cout << "2. View All Transactions\n";
    cout << "3. Generate Financial Summary\n";
    cout << "4. Edit Transaction\n";
    cout << "5. Delete Transaction\n";
    cout << "6. Filter by Category\n";
    cout << "7. Filter by Date Range\n";
    cout << "8. Exit\n";
    cout << "====================================\n";
    cout << "Enter your choice: ";
}

int main() {
    /*Transaction testTransaction( 1,"14-9-2025","Expense",24.99,"Food","Brunch with friends");//calling the class and then calling the constructor,naming it testTransaction
    cout<<"Testing the display function"<<endl;
    testTransaction.display();//in order to access the get() function, we need to initialize the constructor with it as well*/
    TransactionManager manager;

    manager.loadFromFile(FILENAME);
    int choice=0;

    while (true){
        displayMenu();

        cin>>choice;

        if (cin.fail()) {
            cout << "\n[Error] Invalid input. Please enter a number corresponding to a menu option.\n";
            
            // 1. Clear the error flag on std::cin so we can use it again.
            cin.clear();
            
            // 2. Discard the rest of the line from the input buffer.
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            // 3. Skip the rest of this loop iteration and start over.
            // The 'continue' statement jumps immediately to the next 'while' check.
            continue; 
        }


        switch (choice) {
            case 1: { // The curly braces create a new scope for our variables.
                // Declare local variables to hold the input for a new transaction.
                string date, type, category, description;
                double amount;

                // Prompt the user for each detail and read the input.
                cout << "Enter date (YYYY-MM-DD): ";
                cin >> date;

                cout << "Enter type (income/expense): ";
                cin >> type;

                cout << "Enter amount: ";
                cin >> amount;

                cout << "Enter category: ";
                cin >> category;

                cout << "Enter description: ";
                // This is the CRUCIAL step to handle the newline character left by `std::cin >> amount;`
                // `std::cin.ignore()` discards the leftover newline from the input buffer.
                cin.ignore(); 
                // `std::getline` reads the entire line of text, including spaces, into the description.
                getline(cin, description);

                // With all the data collected, call the manager to do its job.
                manager.addTransaction(date, type, amount, category, description);

                // Provide feedback to the user.
                cout << "\nTransaction added successfully!\n";
                break; 
            }
            
            case 2:
                
                {manager.viewAllTransactions();
                break;}
            
            case 3: 
                {cout << "\nGenerating financial summary...\n";
                manager.generateSummary();
                break;}
            
            case 4:
                
                {manager.editTransaction(FILENAME);
                break;}
            
            case 5:
                
                {manager.deleteTransaction(FILENAME);
                break;}
            
            case 6:
                 {cout << "Enter category to filter by: ";
                
                // IMPORTANT: Clear the input buffer. The previous `std::cin >> choice;`
                // left a newline character ('\n') in the buffer. We must discard it
                // before we can use std::getline successfully.
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                
                string category;
                // Use std::getline to read the entire line, allowing for categories with spaces.
                getline(cin, category);

                // Call the powerful method we already built in TransactionManager.
                manager.viewByCategory(category);
                 break;
                 }
            case 7:
                { cout << "Enter start date (YYYY-MM-DD): ";
                // Clear the input buffer just like in the previous case.
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                string startDate;
                getline(std::cin, startDate);

                // Prompt for the end date. No need for another cin.ignore() here,
                // as the previous input was handled by getline.
                cout << "Enter end date (YYYY-MM-DD): ";
                string endDate;
                getline(std::cin, endDate);

                // Call the corresponding method in TransactionManager with the two dates.
                manager.viewByDateRange(startDate, endDate);
                 break;
                }

            case 8:
                { manager.saveToFile(FILENAME);
                cout << "\nThank you for using the Personal Finance Tracker. Goodbye!\n";
                return 0;
                }
            default:
                // Handle cases where the user enters a number that is not 1, 2, or 3.
                cout << "\nInvalid choice. Please try again.\n";
                
                break;
        }
    }
    return 0;
}