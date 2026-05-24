// ============================================================
//         BANKING MANAGEMENT SYSTEM
//         Programming I - Group Project
//         Language: C++
//         Description: A console-based banking system that
//         allows users to manage bank accounts including
//         adding, displaying, searching, updating, deleting,
//         depositing, withdrawing, transferring, and reporting.
// ============================================================

#include <iostream>
#include <string>
#include <limits> // Required for clearing input stream buffers
#include <cctype> // Required for checking character types (isdigit)
using namespace std;

// --------------------------------------------------------
// HELPER FUNCTIONS FOR INPUT VALIDATION
// --------------------------------------------------------

// Robustly gets an integer from the user, rejecting text strings
int getValidInt(string prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clean trailing newlines
            return value;
        } else {
            cout << "  >> Invalid input! Please enter a valid number.\n";
            cin.clear(); // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
        }
    }
}

// Robustly gets a double from the user, rejecting text strings
double getValidDouble(string prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clean trailing newlines
            return value;
        } else {
            cout << "  >> Invalid input! Please enter a valid decimal number.\n";
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        }
    }
}

// Checks if a string contains any numeric digits
bool hasNumbers(const string &str) {
    for (char const &c : str) {
        if (isdigit(c)) return true;
    }
    return false;
}

int main() {

    // --------------------------------------------------------
    // CONSTANTS
    // --------------------------------------------------------
    const int MAX_ACCOUNTS = 100;
    const int ACC_START = 1001; 

    // --------------------------------------------------------
    // MUTABLE VARIABLES FOR CUSTOM CREDENTIALS
    // --------------------------------------------------------
    string adminUsername;
    string adminPassword;

    // --------------------------------------------------------
    // ARRAYS TO STORE ACCOUNT RECORDS
    // --------------------------------------------------------
    int    accNumber[MAX_ACCOUNTS];     
    string accName[MAX_ACCOUNTS];       
    string accPhone[MAX_ACCOUNTS];      
    double accBalance[MAX_ACCOUNTS];    
    string accType[MAX_ACCOUNTS];       
    int    totalAccounts = 0;           

    // Pointers to arrays
    int    *pAccNumber  = accNumber;
    string *pAccName    = accName;
    string *pAccPhone   = accPhone;
    double *pAccBalance = accBalance;
    string *pAccType    = accType;
    int    *pTotal      = &totalAccounts;

    // --------------------------------------------------------
    // VARIABLES
    // --------------------------------------------------------
    string inputUser, inputPass;
    int    choice, subChoice;
    bool   loggedIn = false;
    bool   running  = true;

    // --------------------------------------------------------
    // SYSTEM INITIALIZATION / REGISTRATION
    // --------------------------------------------------------
    cout << "\n";
    cout << "  =============================================\n";
    cout << "  ==       SYSTEM CREDENTIAL SETUP           ==\n";
    cout << "  =============================================\n";
    cout << "  Create Administrator Username: ";
    cin >> adminUsername;
    cout << "  Create Administrator Password: ";
    cin >> adminPassword;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer
    cout << "  >> Administrative credentials saved successfully!\n\n";

    // --------------------------------------------------------
    // LOGIN SCREEN
    // --------------------------------------------------------
    cout << "  =============================================\n";
    cout << "           BANKING MANAGEMENT SYSTEM            \n";
    cout << "  =============================================\n";
    cout << "  Please log in to continue.\n\n";

    int loginAttempts = 0;

    while (!loggedIn && loginAttempts < 3) {
        cout << "  Username: ";
        cin >> inputUser;
        cout << "  Password: ";
        cin >> inputPass;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer

        if (inputUser == adminUsername && inputPass == adminPassword) {
            loggedIn = true;
            cout << "\n  >> Login successful! Welcome, " << inputUser << ".\n";
        } else {
            loginAttempts++;
            cout << "  >> Incorrect username or password. ";
            if (loginAttempts < 3)
                cout << "Try again (" << (3 - loginAttempts) << " attempt(s) left).\n\n";
            else
                cout << "Too many failed attempts. Exiting.\n";
        }
    }

    if (!loggedIn) return 0;

    // --------------------------------------------------------
    // MAIN MENU LOOP
    // --------------------------------------------------------
    while (running) {

        cout << "\n";
        cout << "  =============================================\n";
        cout << "           BANKING MANAGEMENT SYSTEM            \n";
        cout << "  =============================================\n";
        cout << "   1.  Add New Account\n";
        cout << "   2.  Display All Accounts\n";
        cout << "   3.  Search Account\n";
        cout << "   4.  Update Account\n";
        cout << "   5.  Delete Account\n";
        cout << "   6.  Deposit Money\n";
        cout << "   7.  Withdraw Money\n";
        cout << "   8.  Transfer Money\n";
        cout << "   9.  Check Balance\n";
        cout << "  10.  Generate Report\n";
        cout << "  11.  Exit\n";
        cout << "  =============================================\n";
        
        choice = getValidInt("  Enter your choice: ");

        // ====================================================
        // 1. ADD NEW ACCOUNT
        // ====================================================
        if (choice == 1) {

            cout << "\n  --- Add New Account ---\n";

            if (*pTotal >= MAX_ACCOUNTS) {
                cout << "  >> Maximum account limit reached!\n";
            } else {

                int newAccNum = getValidInt("  Enter Account Number   : ");

                bool duplicate = false;
                for (int i = 0; i < *pTotal; i++) {
                    if (*(pAccNumber + i) == newAccNum) {
                        duplicate = true;
                        break;
                    }
                }

                if (duplicate) {
                    cout << "  >> Account number already exists!\n";
                } else {
                    string newName, newPhone, newType;
                    double newBalance;

                    // VALIDATION: Names cannot contain digits
                    while (true) {
                        cout << "  Enter Full Name        : ";
                        getline(cin, newName);
                        if (hasNumbers(newName)) {
                            cout << "  >> Invalid Name! Names cannot contain numbers.\n";
                        } else if (newName.empty()) {
                            cout << "  >> Name cannot be empty.\n";
                        } else {
                            break;
                        }
                    }

                    // PHONE NUMBER: string type natively accepts alphabets/symbols seamlessly
                    while (true) {
                        cout << "  Enter Phone Number     : ";
                        getline(cin, newPhone);
                        if (newPhone.empty()) {
                            cout << "  >> Phone number cannot be empty.\n";
                        } else {
                            break;
                        }
                    }

                    // BALANCE: Numeric double required for financial math functions
                    while (true) {
                        newBalance = getValidDouble("  Enter Initial Balance  : ");
                        if (newBalance < 0) {
                            cout << "  >> Balance cannot be negative!\n";
                        } else {
                            break;
                        }
                    }

                    // Choose account type
                    cout << "\n  Account Types:\n";
                    cout << "    1. Savings\n";
                    cout << "    2. Checking\n";
                    cout << "    3. Current\n";
                    
                    int typeChoice = getValidInt("  Select type: ");

                    if (typeChoice == 1) newType = "Savings";
                    else if (typeChoice == 2) newType = "Checking";
                    else if (typeChoice == 3) newType = "Current";
                    else newType = "Savings"; // default

                    // Save to arrays using pointers
                    *(pAccNumber  + *pTotal) = newAccNum;
                    *(pAccName    + *pTotal) = newName;
                    *(pAccPhone   + *pTotal) = newPhone;
                    *(pAccBalance + *pTotal) = newBalance;
                    *(pAccType    + *pTotal) = newType;
                    (*pTotal)++;

                    cout << "  >> Account added successfully!\n";
                }
            }

        // ====================================================
        // 2. DISPLAY ALL ACCOUNTS
        // ====================================================
        } else if (choice == 2) {

            cout << "\n  --- All Accounts ---\n";

            if (*pTotal == 0) {
                cout << "  >> No accounts found.\n";
            } else {
                cout << "\n";
                cout << "  -----------------------------------------------------------------------\n";
                cout << "  | Acc No  | Full Name            | Phone         | Type      | Balance  |\n";
                cout << "  -----------------------------------------------------------------------\n";

                for (int i = 0; i < *pTotal; i++) {
                    cout << "  | ";
                    cout.width(7); cout << left << *(pAccNumber + i) << " | ";
                    cout.width(20); cout << left << *(pAccName + i) << " | ";
                    cout.width(13); cout << left << *(pAccPhone + i) << " | ";
                    cout.width(9); cout << left << *(pAccType + i) << " | ";
                    cout.width(8); cout << left << *(pAccBalance + i) << " |\n";
                }

                cout << "  -----------------------------------------------------------------------\n";
                cout << "  Total accounts: " << *pTotal << "\n";
            }

        // ====================================================
        // 3. SEARCH ACCOUNT
        // ====================================================
        } else if (choice == 3) {

            cout << "\n  --- Search Account ---\n";
            cout << "   1. Search by Account Number\n";
            cout << "   2. Search by Customer Name\n";
            subChoice = getValidInt("  Enter choice: ");

            bool found = false;

            if (subChoice == 1) {
                int searchNum = getValidInt("  Enter Account Number: ");

                for (int i = 0; i < *pTotal; i++) {
                    if (*(pAccNumber + i) == searchNum) {
                        cout << "\n  >> Account Found:\n";
                        cout << "     Account No  : " << *(pAccNumber  + i) << "\n";
                        cout << "     Name        : " << *(pAccName    + i) << "\n";
                        cout << "     Phone       : " << *(pAccPhone   + i) << "\n";
                        cout << "     Type        : " << *(pAccType    + i) << "\n";
                        cout << "     Balance     : " << *(pAccBalance + i) << "\n";
                        found = true;
                        break;
                    }
                }

            } else if (subChoice == 2) {
                string searchName;
                cout << "  Enter Customer Name: ";
                getline(cin, searchName);

                for (int i = 0; i < *pTotal; i++) {
                    string stored = *(pAccName + i);
                    if (stored.find(searchName) != string::npos) {
                        cout << "\n  >> Account Found:\n";
                        cout << "     Account No  : " << *(pAccNumber  + i) << "\n";
                        cout << "     Name        : " << *(pAccName    + i) << "\n";
                        cout << "     Phone       : " << *(pAccPhone   + i) << "\n";
                        cout << "     Type        : " << *(pAccType    + i) << "\n";
                        cout << "     Balance     : " << *(pAccBalance + i) << "\n";
                        found = true;
                    }
                }
            }

            if (!found) cout << "  >> No matching account found.\n";

        // ====================================================
        // 4. UPDATE ACCOUNT
        // ====================================================
        } else if (choice == 4) {

            cout << "\n  --- Update Account ---\n";
            int updateNum = getValidInt("  Enter Account Number to update: ");

            int idx = -1;
            for (int i = 0; i < *pTotal; i++) {
                if (*(pAccNumber + i) == updateNum) {
                    idx = i;
                    break;
                }
            }

            if (idx == -1) {
                cout << "  >> Account not found.\n";
            } else {
                cout << "\n  What would you like to update?\n";
                cout << "   1. Name\n";
                cout << "   2. Phone Number\n";
                cout << "   3. Account Type\n";
                subChoice = getValidInt("  Enter choice: ");

                if (subChoice == 1) {
                    string newName;
                    cout << "  Current Name : " << *(pAccName + idx) << "\n";
                    
                    while (true) {
                        cout << "  New Name     : ";
                        getline(cin, newName);
                        if (hasNumbers(newName)) {
                            cout << "  >> Invalid Name! Names cannot contain numbers.\n";
                        } else if (newName.empty()) {
                            cout << "  >> Name cannot be empty.\n";
                        } else {
                            *(pAccName + idx) = newName;
                            break;
                        }
                    }
                    cout << "  >> Name updated successfully!\n";

                } else if (subChoice == 2) {
                    cout << "  Current Phone : " << *(pAccPhone + idx) << "\n";
                    cout << "  New Phone     : ";
                    getline(cin, *(pAccPhone + idx));
                    cout << "  >> Phone updated successfully!\n";

                } else if (subChoice == 3) {
                    cout << "  Current Type : " << *(pAccType + idx) << "\n";
                    cout << "  Account Types:\n";
                    cout << "     1. Savings\n";
                    cout << "     2. Checking\n";
                    cout << "     3. Current\n";
                    
                    int typeChoice = getValidInt("  Select new type: ");

                    if      (typeChoice == 1) *(pAccType + idx) = "Savings";
                    else if (typeChoice == 2) *(pAccType + idx) = "Checking";
                    else if (typeChoice == 3) *(pAccType + idx) = "Current";
                    else cout << "  >> Invalid type. No changes made.\n";

                    cout << "  >> Account type updated successfully!\n";
                } else {
                    cout << "  >> Invalid option.\n";
                }
            }

        // ====================================================
        // 5. DELETE ACCOUNT
        // ====================================================
        } else if (choice == 5) {

            cout << "\n  --- Delete Account ---\n";
            int delNum = getValidInt("  Enter Account Number to delete: ");

            int idx = -1;
            for (int i = 0; i < *pTotal; i++) {
                if (*(pAccNumber + i) == delNum) {
                    idx = i;
                    break;
                }
            }

            if (idx == -1) {
                cout << "  >> Account not found.\n";
            } else {
                cout << "  Account: " << *(pAccName + idx) << " (Acc No: " << delNum << ")\n";
                int confirm = getValidInt("  Are you sure you want to delete? (1=Yes / 0=No): ");

                if (confirm == 1) {
                    for (int i = idx; i < *pTotal - 1; i++) {
                        *(pAccNumber  + i) = *(pAccNumber  + i + 1);
                        *(pAccName    + i) = *(pAccName    + i + 1);
                        *(pAccPhone   + i) = *(pAccPhone   + i + 1);
                        *(pAccBalance + i) = *(pAccBalance + i + 1);
                        *(pAccType    + i) = *(pAccType    + i + 1);
                    }
                    (*pTotal)--;
                    cout << "  >> Account deleted successfully!\n";
                } else {
                    cout << "  >> Delete cancelled.\n";
                }
            }

        // ====================================================
        // 6. DEPOSIT MONEY
        // ====================================================
        } else if (choice == 6) {

            cout << "\n  --- Deposit Money ---\n";
            int depNum = getValidInt("  Enter Account Number: ");

            int idx = -1;
            for (int i = 0; i < *pTotal; i++) {
                if (*(pAccNumber + i) == depNum) {
                    idx = i;
                    break;
                }
            }

            if (idx == -1) {
                cout << "  >> Account not found.\n";
            } else {
                double amount;
                cout << "  Current Balance : " << *(pAccBalance + idx) << "\n";
                
                while (true) {
                    amount = getValidDouble("  Enter deposit amount: ");
                    if (amount <= 0) {
                        cout << "  >> Deposit amount must be greater than zero!\n";
                    } else {
                        break;
                    }
                }

                *(pAccBalance + idx) += amount;
                cout << "  >> Deposit successful!\n";
                cout << "  New Balance: " << *(pAccBalance + idx) << "\n";
            }

        // ====================================================
        // 7. WITHDRAW MONEY
        // ====================================================
        } else if (choice == 7) {

            cout << "\n  --- Withdraw Money ---\n";
            int withNum = getValidInt("  Enter Account Number: ");

            int idx = -1;
            for (int i = 0; i < *pTotal; i++) {
                if (*(pAccNumber + i) == withNum) {
                    idx = i;
                    break;
                }
            }

            if (idx == -1) {
                cout << "  >> Account not found.\n";
            } else {
                double amount;
                cout << "  Current Balance : " << *(pAccBalance + idx) << "\n";
                
                while (true) {
                    amount = getValidDouble("  Enter withdrawal amount: ");
                    if (amount <= 0) {
                        cout << "  >> Withdrawal amount must be greater than zero!\n";
                    } else if (amount > *(pAccBalance + idx)) {
                        cout << "  >> Insufficient balance!\n";
                    } else {
                        break;
                    }
                }

                *(pAccBalance + idx) -= amount;
                cout << "  >> Withdrawal successful!\n";
                cout << "  Remaining Balance: " << *(pAccBalance + idx) << "\n";
            }

        // ====================================================
        // 8. TRANSFER MONEY
        // ====================================================
        } else if (choice == 8) {

            cout << "\n  --- Transfer Money ---\n";
            int fromNum = getValidInt("  Enter Source Account Number      : ");
            int toNum   = getValidInt("  Enter Destination Account Number : ");

            int fromIdx = -1, toIdx = -1;
            for (int i = 0; i < *pTotal; i++) {
                if (*(pAccNumber + i) == fromNum) fromIdx = i;
                if (*(pAccNumber + i) == toNum)   toIdx   = i;
            }

            if (fromIdx == -1) {
                cout << "  >> Source account not found.\n";
            } else if (toIdx == -1) {
                cout << "  >> Destination account not found.\n";
            } else if (fromNum == toNum) {
                cout << "  >> Source and destination cannot be the same!\n";
            } else {
                double amount;
                cout << "  Source Balance : " << *(pAccBalance + fromIdx) << "\n";
                
                while (true) {
                    amount = getValidDouble("  Enter transfer amount: ");
                    if (amount <= 0) {
                        cout << "  >> Transfer amount must be greater than zero!\n";
                    } else if (amount > *(pAccBalance + fromIdx)) {
                        cout << "  >> Insufficient balance in source account!\n";
                    } else {
                        break;
                    }
                }

                *(pAccBalance + fromIdx) -= amount;
                *(pAccBalance + toIdx)   += amount;
                cout << "  >> Transfer successful!\n";
                cout << "  From: " << *(pAccName + fromIdx) << " -> Balance: " << *(pAccBalance + fromIdx) << "\n";
                cout << "  To  : " << *(pAccName + toIdx)   << " -> Balance: " << *(pAccBalance + toIdx)   << "\n";
            }

        // ====================================================
        // 9. CHECK BALANCE
        // ====================================================
        } else if (choice == 9) {

            cout << "\n  --- Check Balance ---\n";
            int balNum = getValidInt("  Enter Account Number: ");

            bool found = false;
            for (int i = 0; i < *pTotal; i++) {
                if (*(pAccNumber + i) == balNum) {
                    cout << "\n  Account Holder : " << *(pAccName    + i) << "\n";
                    cout << "  Account Type  : " << *(pAccType    + i) << "\n";
                    cout << "  Balance       : " << *(pAccBalance + i) << "\n";
                    found = true;
                    break;
                }
            }

            if (!found) cout << "  >> Account not found.\n";

        // ====================================================
        // 10. GENERATE REPORT
        // ====================================================
        } else if (choice == 10) {

            cout << "\n  --- Bank Report ---\n";
            cout << "  =============================================\n";

            double totalBalance = 0;
            int savingsCount  = 0;
            int checkingCount = 0;
            int currentCount  = 0;

            for (int i = 0; i < *pTotal; i++) {
                totalBalance += *(pAccBalance + i);
                if (*(pAccType + i) == "Savings")  savingsCount++;
                if (*(pAccType + i) == "Checking") checkingCount++;
                if (*(pAccType + i) == "Current")  currentCount++;
            }

            cout << "  Total Number of Accounts : " << *pTotal        << "\n";
            cout << "  Total Bank Balance       : " << totalBalance     << "\n";
            cout << "  -----\n";
            cout << "  Savings  Accounts : " << savingsCount  << "\n";
            cout << "  Checking Accounts : " << checkingCount << "\n";
            cout << "  Current  Accounts : " << currentCount  << "\n";
            cout << "  =============================================\n";

        // ====================================================
        // 11. EXIT
        // ====================================================
        } else if (choice == 11) {

            cout << "\n  >> Thank you for using the Banking Management System. Goodbye!\n\n";
            running = false;

        } else {
            cout << "\n  >> Invalid choice. Please enter a number from 1 to 11.\n";
        }

    } 

    return 0;
}