#ifndef MPESA_H
#define MPESA_H

#include <string>
#include <vector>
#include <unordered_map>

struct LoanData {
    int amount;
    int remainingAmount;
    std::string dateTaken;
    std::string dueDate;
    bool isActive;
};

struct UserData {
    // Hashed representation of the user's PIN. Stored as a string so that
    // legacy data files (which stored the PIN in plaintext) can still be
    // loaded and silently migrated on the next save.
    std::string pinHash;
    int balance;
    std::string name;
    std::string phoneNumber;
    std::string gender;
    std::string region;
    std::string securityQuestion;
    std::string securityAnswer;
    std::vector<std::string> transactionHistory;
    LoanData currentLoan;
    int creditScore; // 0-100, higher is better
};

// Transaction helpers
std::string generateTransactionID();
std::string getNetwork(const std::string &phoneNumber);
void withdrawCash(UserData &userData);
void buyAirtime(UserData &userData);
void sendMoney(UserData &userData);
void lipaNaMpesa(UserData &userData);
void viewAccount(const UserData &userData);
void viewSettings(UserData &userData);

// Persistence
bool isFirstRun();
void saveUserData(const UserData &data);
UserData loadUserData();
void addTransaction(UserData &userData, const std::string &transaction);
void initializeNewUser(UserData &userData);
int displayMenu(UserData &userData);

// UI helpers
void showProcessing(const std::string &message = "Processing");
void showSuccess(const std::string &message);
void showError(const std::string &message);
void showHelp();
void clearScreen();

// Features
void addMoney(UserData &userData);
std::string getCurrentDateTime();
std::string getCurrentDate();
void generateMiniStatement(const UserData &userData);
void scheduledPayment(UserData &userData);
void billPayment(UserData &userData);
void mobileLoans(UserData &userData);
void internationalTransfer(UserData &userData);
void qrPayment(UserData &userData);

// PIN hashing
std::string hashPin(int pin);
bool verifyPinHash(int pin, const std::string &storedHash);

// Shared fee calculation for send/withdraw transactions
double calculateMpesaFee(int amount);

#endif
