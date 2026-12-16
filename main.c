/* ============================================================
   MERO WALLET
   My semester project - CS 101
   ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>   // need this for getch() to hide the PIN

// file names
#define USERS_FILE        "users.txt"
#define TRANSACTIONS_FILE "transactions.txt"

// some limits i set so  dont have numbers everywhere
#define MAX_USERS 100
#define NAME_LEN  50
#define PHONE_LEN 11
#define PIN_LEN   8

#define ADMIN_PHONE "9812345678"
#define ADMIN_PIN   "123456"

// this is the blueprint for one user account
typedef struct {
    char name[NAME_LEN];
    char phone[PHONE_LEN];
    char pin[PIN_LEN];
    float balance;
} Account;

// global array to hold all users while the program is running
Account users[MAX_USERS];
int totalUsers = 0;
int loggedInUserIndex = -1; // -1 means no one is logged in right now

// function prototypes
void loadAllData();
void saveAllData();
void logTransaction(char sender[], char receiver[], float amount, char type[]);

int  validateNumeric(char str[]);
void readNumericField(char prompt[], char buffer[], int maxLen, int isPin);
void clearInputBuffer();

void mainMenu();
void adminLoginMenu();
void adminDashboard();
void registrationMenu();
void userLoginMenu();
void userDashboard();

void adminViewUserDetail();
void adminViewUserTransactions();
void adminDeleteUser();

//  MAIN


int main() {
    loadAllData(); // pull everything from the file into our array first

    printf("================================================\n");
    printf("      Welcome to MERO WALLET \n");
    printf("================================================\n");

    mainMenu(); // this loops until the user picks exit

    printf("\nThank you for using MERO WALLET. Goodbye!\n");
    return 0;
}


/*
   FILE STUFF
   We load once at start, save every time something changes.
    */

// reads users.txt and fills the users[] array
void loadAllData() {
    FILE *file = fopen(USERS_FILE, "r");

    // if the file doesnt exist yet thats fine, just start empty
    if (file == NULL) {
        totalUsers = 0;
        return;
    }

    totalUsers = 0;

    // each line in the file looks like: phone,pin,name,balance
    // fscanf with %[^,] reads everything up to the next comma
    while (fscanf(file, " %[^,],%[^,],%[^,],%f\n",
                  users[totalUsers].phone,
                  users[totalUsers].pin,
                  users[totalUsers].name,
                  &users[totalUsers].balance) == 4) {
        totalUsers++;
        if (totalUsers >= MAX_USERS) break; // dont go past the array size
    }

    fclose(file);
}

// wipes users.txt and rewrites it from the array
// we call this every time we add, edit, or delete anything
void saveAllData() {
    FILE *file = fopen(USERS_FILE, "w"); // "w" erases old content automatically

    if (file == NULL) {
        printf("Error: Could not save data to file!\n");
        return;
    }

    int i;
    for (i = 0; i < totalUsers; i++) {
        fprintf(file, "%s,%s,%s,%.2f\n",
                users[i].phone, users[i].pin, users[i].name, users[i].balance);
    }

    fclose(file);
}

// appends one transaction line to the log file
// "a" mode adds to the end without deleting old records
void logTransaction(char sender[], char receiver[], float amount, char type[]) {
    FILE *file = fopen(TRANSACTIONS_FILE, "a");
    if (file != NULL) {
        fprintf(file, "%s,%s,%.2f,%s\n", sender, receiver, amount, type);
        fclose(file);
    }
}

//   HELPER FUNCTIONS

// checks that every character in a string is a digit
// returns 1 if yes, 0 if no
int validateNumeric(char str[]) {
    if (strlen(str) == 0) return 0;

    int i;
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] < '0' || str[i] > '9') {
            return 0;
        }
    }
    return 1;
}

// cleaning the buffer here so names dont get skipped after scanf
// scanf leaves a '\n' behind and fgets picks it up immediately otherwise
void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        // just keep reading until the newline is gone
    }
}

// gets a number-only input from the user
// if isPin is 1, it shows '*' instead of the actual characters
void readNumericField(char prompt[], char buffer[], int maxLen, int isPin) {

    while (1) {
        printf("%s", prompt);

        if (isPin == 1) {
            // hidden input mode - use getch so nothing shows on screen
            int i = 0;
            char ch;

            while (1) {
                ch = getch();

                if (ch == 13) { // enter key
                    break;
                } else if (ch == 8) { // backspace key
                    if (i > 0) {
                        i--;
                        printf("\b \b"); // erase the last * on screen
                    }
                } else if (i < maxLen - 1) {
                    buffer[i] = ch;
                    i++;
                    printf("*"); // show a star instead of the real character
                }
            }

            buffer[i] = '\0';
            printf("\n");

        } else {
            // normal input for things like phone numbers
            scanf("%s", buffer);
            clearInputBuffer(); // cleaning the buffer so fgets works later
        }

        if (validateNumeric(buffer) == 1) {
            break; // input is good, stop asking
        }

        printf("Invalid Input! Only numbers (0-9) allowed. Please try again.\n");
    }
}

//MENUS

void mainMenu() {
    int choice;

    while (1) {
        printf("\n================================================\n");
        printf("                  MAIN MENU\n");
        printf("================================================\n");
        printf("  1. Admin Log In\n");
        printf("  2. Registration\n");
        printf("  3. User Log In\n");
        printf("  4. Exit\n");
        printf("================================================\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        clearInputBuffer(); // clear the enter key left behind by scanf

        if (choice == 1) {
            adminLoginMenu();
        } else if (choice == 2) {
            registrationMenu();
        } else if (choice == 3) {
            userLoginMenu();
        } else if (choice == 4) {
            return;
        } else {
            printf("Invalid choice! Enter 1-4.\n");
        }
    }
}

void adminLoginMenu() {
    char phone[PHONE_LEN];
    char pin[PIN_LEN];

    printf("\n--- Admin Login ---\n");
    readNumericField("Enter Phone Number: ", phone, PHONE_LEN, 0);
    readNumericField("Enter PIN: ", pin, PIN_LEN, 1);

    // strcmp returns 0 when strings match
    if (strcmp(phone, ADMIN_PHONE) == 0 && strcmp(pin, ADMIN_PIN) == 0) {
        printf("\nLogin Successful. Welcome Admin!\n");
        adminDashboard();
    } else {
        printf("\nIncorrect Phone Number or PIN.\n");
    }
}

void adminDashboard() {
    int choice;

    while (1) {
        printf("\n================================================\n");
        printf("                ADMIN DASHBOARD\n");
        printf("================================================\n");
        printf("  1. View user detail\n");
        printf("  2. View user transaction\n");
        printf("  3. Delete User\n");
        printf("  4. Log out\n");
        printf("================================================\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        clearInputBuffer();

        if (choice == 1) {
            adminViewUserDetail();
        } else if (choice == 2) {
            adminViewUserTransactions();
        } else if (choice == 3) {
            adminDeleteUser();
        } else if (choice == 4) {
            return; // goes back to main menu
        } else {
            printf("Invalid Choice! Enter 1-4.\n");
        }
    }
}

void registrationMenu() {
    char phone[PHONE_LEN];

    printf("\n--- Registration ---\n");
    readNumericField("Enter Phone Number: ", phone, PHONE_LEN, 0);
// new validation: check if phone number is exactly 10 digits
if(strlen(phone)!=10){
    printf("\nRegistration Failed! phone number must be exactly 10 digits.\n");
    return;
}
    // loop through all users to see if this phone is already taken
    int i;
    for (i = 0; i < totalUsers; i++) {
        if (strcmp(users[i].phone, phone) == 0) {
            printf("\nAccount already exist!\n");
            return;
        }
    }

    // phone is unique so we can register them
    strcpy(users[totalUsers].phone, phone);

    // using fgets here because names can have spaces, scanf cant handle that
    printf("Enter first Name: ");
    fgets(users[totalUsers].name, NAME_LEN, stdin);

    // fgets keeps the newline at the end, this removes it
    users[totalUsers].name[strcspn(users[totalUsers].name, "\n")] = '\0';


    readNumericField("Create PIN: ", users[totalUsers].pin, PIN_LEN, 1);

    users[totalUsers].balance = 0.0; // new accounts start with zero

    loggedInUserIndex = totalUsers; // remember which slot this user is at
    totalUsers++;

    saveAllData(); // write to file right away so we dont lose the new user
    printf("\nRegistration Successful!\n");
    userDashboard(); // take them straight to the dashboard
}

void userLoginMenu() {
    char phone[PHONE_LEN];
    char pin[PIN_LEN];

    printf("\n--- User Login ---\n");
    readNumericField("Enter Phone Number: ", phone, PHONE_LEN, 0);
    readNumericField("Enter PIN: ", pin, PIN_LEN, 1);

    // loop through all users to find a match
    int i;
    for (i = 0; i < totalUsers; i++) {
        if (strcmp(users[i].phone, phone) == 0 && strcmp(users[i].pin, pin) == 0) {
            printf("\nLogin Successful! Welcome, %s\n", users[i].name);
            loggedInUserIndex = i;
            userDashboard();
            return;
        }
    }

    printf("\nIncorrect Phone Number or PIN.\n");
}

void userDashboard() {
    int choice;
    int current = loggedInUserIndex; // shorter to type than the full global name

    while (1) {
        printf("\n================================================\n");
        printf("                USER DASHBOARD\n");
        printf("  User: %s | Balance: Rs. %.2f\n", users[current].name, users[current].balance);
        printf("================================================\n");
        printf("  1. View detail\n");
        printf("  2. Transfer Amount\n");
        printf("  3. Deposit\n");
        printf("  4. Log Out\n");
        printf("================================================\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        clearInputBuffer();

       if (choice == 1) {
            //  Print the profile info first
            printf("\n================================================\n");
            printf("            USER PROFILE DETAILS\n");
            printf("================================================\n");
            printf("Full Name   : %s\n", users[current].name);
            printf("Phone Number: %s\n", users[current].phone);
            printf("Balance     : Rs. %.2f\n", users[current].balance);
            printf("------------------------------------------------\n");

            //  Read and display this specific user's transaction statement
            printf("              TRANSACTION HISTORY\n");
            printf("------------------------------------------------\n");

            FILE *file = fopen(TRANSACTIONS_FILE, "r");
            if (file == NULL) {
                printf("No transaction records found in the system.\n");
            } else {
                char sPhone[PHONE_LEN];
                char rPhone[PHONE_LEN];
                char type[20];
                float amt;
                int recordsFound = 0;

                // Read the transaction text file row by row
                while (fscanf(file, " %[^,],%[^,],%f,%s\n", sPhone, rPhone, &amt, type) == 4) {
                    // Filter: check if logged-in user phone matches sender or receiver
                    if (strcmp(sPhone, users[current].phone) == 0 || strcmp(rPhone, users[current].phone) == 0) {

                        if (strcmp(type, "Deposit") == 0) {
                            printf("[DEPOSIT]  Loaded Rs. %.2f into your wallet\n", amt);
                        } else if (strcmp(sPhone, users[current].phone) == 0) {
                            printf("[SENT]     Rs. %.2f sent to %s\n", amt, rPhone);
                        } else {
                            printf("[RECEIVED] Rs. %.2f received from %s\n", amt, sPhone);
                        }
                        recordsFound = 1;
                    }
                }
                fclose(file);

                if (recordsFound == 0) {
                    printf("You haven't made any transactions yet.\n");
                }
            }
            printf("================================================\n");
        }
        else if (choice == 2) {
            char recPhone[PHONE_LEN];
            int recIndex = -1; // will stay -1 if we cant find the receiver

            printf("\n--- Transfer Funds ---\n");
            readNumericField("Enter receiver's number: ", recPhone, PHONE_LEN, 0);

            // loop through all users to find a match for the receiver phone
            int i;
            for (i = 0; i < totalUsers; i++) {
                if (strcmp(users[i].phone, recPhone) == 0) {
                    recIndex = i;
                    break;
                }
            }

            if (recIndex == -1) {
                printf("\nReceiver not found.\n");
            } else {
                float amt;
                printf("Enter Amount: Rs. ");
                scanf("%f", &amt);
                clearInputBuffer();

                if (amt > users[current].balance) {
                    printf("\nInsufficient Balance.\n");
                } else if (amt <= 0) {
                    printf("\nInvalid Transfer Amount.\n");
                } else {
                    // ask for pin before sending - just to be safe
                    char confirmPin[PIN_LEN];
                    readNumericField("Enter PIN: ", confirmPin, PIN_LEN, 1);

                    if (strcmp(confirmPin, users[current].pin) == 0) {
                        users[current].balance -= amt;
                        users[recIndex].balance += amt;

                        saveAllData();
                        logTransaction(users[current].phone, users[recIndex].phone, amt, "Transfer");

                        printf("\nTransfer Successful!\n");
                    } else {
                        printf("\nWrong PIN.\n");
                    }
                }
            }
        }
        else if (choice == 3) {
            float amt;
            printf("\n--- Deposit Funds ---\n");
            printf("Enter Amount: Rs. ");
            scanf("%f", &amt);
            clearInputBuffer();

            if (amt <= 0 ) {
                printf("\nInvalid Amount.\n");
            }
            else if(amt > 1000000){
                printf("\n Maximum deposit limit is Rs.1000000");
            }

            else {
                users[current].balance += amt;
                saveAllData();
                logTransaction("DEPOSIT", users[current].phone, amt, "Deposit");
                printf("\nAmount deposited successfully Rs. %.2f\n", amt);
            }
        }
        else if (choice == 4) {
            loggedInUserIndex = -1; // nobody is logged in now
            return;
        }
        else {
            printf("Invalid choice! Enter 1-4.\n");
        }
    }
}

  // ADMIN ACTIONS

void adminViewUserDetail() {
    printf("\n========================================================\n");
    printf("               ADMIN: ALL REGISTERED USERS              \n");
    printf("========================================================\n");

    // Check if there are any users registered in the system
    if (totalUsers == 0) {
        printf("No users registered in the system yet.\n");
        printf("========================================================\n");
        return;
    }

    // Print table headers
    // %-4s  = Left-aligned index slot
    // %-20s = Left-aligned name field (up to 20 spaces)
    // %-15s = Left-aligned phone number field
    // %-12s = Left-aligned balance field
    printf("%-4s | %-20s | %-15s | %-12s\n", "S.N.", "Full Name", "Phone Number", "Balance");
    printf("--------------------------------------------------------\n");

    int i;
    for (i = 0; i < totalUsers; i++) {
        printf("%-4d | %-20s | %-15s | Rs. %-10.2f\n",
               i + 1,
               users[i].name,
               users[i].phone,
               users[i].balance);
    }

    printf("========================================================\n");
    printf("Total Registered Users: %d\n", totalUsers);
    printf("========================================================\n");
}

void adminViewUserTransactions() {
    char targetPhone[PHONE_LEN];

    printf("\n--- Admin: View User Transactions ---\n");
    readNumericField("Enter user Phone number: ", targetPhone, PHONE_LEN, 0);

    FILE *file = fopen(TRANSACTIONS_FILE, "r");
    if (file == NULL) {
        printf("\nNo transactions logged in the system yet.\n");
        return;
    }

    char sPhone[PHONE_LEN];
    char rPhone[PHONE_LEN];
    char type[20];
    float amt;
    int matchesFound = 0;

    printf("\n--- History Log for %s ---\n", targetPhone);

    // read the log file one line at a time and print matching records
    while (fscanf(file, " %[^,],%[^,],%f,%s\n", sPhone, rPhone, &amt, type) == 4) {
        if (strcmp(sPhone, targetPhone) == 0 || strcmp(rPhone, targetPhone) == 0) {
            printf("[%s] Sender: %s -> Recipient: %s | Amount: Rs.%.2f\n", type, sPhone, rPhone, amt);
            matchesFound = 1;
        }
    }

    fclose(file);

    if (matchesFound == 0) {
        printf("No records found for this phone number.\n");
    }
}

void adminDeleteUser() {
    char targetPhone[PHONE_LEN];

    printf("\n--- Admin: Delete User ---\n");
    readNumericField("Enter user Phone number: ", targetPhone, PHONE_LEN, 0);

    int targetIndex = -1;
    int i;

    // loop through all users to find a match
    for (i = 0; i < totalUsers; i++) {
        if (strcmp(users[i].phone, targetPhone) == 0) {
            targetIndex = i;
            break;
        }
    }

    if (targetIndex == -1) {
        printf("\nUser not found.\n");
        return;
    }

    printf("\nUser matching: %s\nAre you sure you want to delete? (1 for Yes / 0 for No): ", users[targetIndex].name);

    int confirmation;
    scanf("%d", &confirmation);
    clearInputBuffer();

    if (confirmation == 1) {
        // to delete from an array we shift everything after it one spot to the left
        // then reduce the count so the last duplicate is ignored
        for (i = targetIndex; i < totalUsers - 1; i++) {
            users[i] = users[i + 1];
        }
        totalUsers--;

        saveAllData(); // rewrite the file without the deleted user
        printf("\nUser deleted successfully.\n");
    } else {
        printf("\nDeletion cancelled.\n");
    }
}

