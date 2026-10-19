#include<iostream>
#include <iomanip>
#include <string>
#include <vector>

#include "classes.h"

void setUserName(std::string& name) {
    std::cout << "Enter your name: ";
    std::getline(std::cin, name);
}

void setUserEmail(std::string& email) {
    std::cout << "Enter your email: ";
    std::getline(std::cin, email);
}

void setUserPassword(std::string& password) {
    std::cout << "Enter your password: ";
    std::getline(std::cin, password);
}

const int MAX_GAME_NAME_LENGTH = 25;
const double MAX_GAME_PRICE = 999.99;
const std::string SELL_TRANSACTION_CODE = "03";
const std::string BUY_TRANSACTION_CODE = "04";

// Prompts the user to enter and submit account information and login into an account.
void userLogin() {
}

// Asks the user if they want to logout of the current session, and prints the daily transaction file upon logout.
void userLogout() {
}

// Asks the user if they want to create a new account, then asks the user to submit required information for an account.
void createUser() {
}

// Asks for a game name and price, then puts the game up for sale
void sellGame(Users& seller, std::vector<Game>& availableGames, std::vector<std::string>& dailyTransactions) {
}

// Asks for a game name and seller, then buys the game for the current user
void buyGame(Users& buyer, std::vector<Users*>& accounts, std::vector<Game>& availableGames, std::vector<std::string>& dailyTransactions) {
}

// Prints every game available for purchase
void listAvailableGames(const std::vector<Game>& availableGames) {
    std::cout << "Games available for purchase:\n";
    for (const Game& game : availableGames) {
        if (game.listedThisSession) {
            continue;   // new games aren't for sale until the next session
        }
        std::cout << game.name << " - sold by " << game.sellerUsername << " - $"
                  << std::fixed << std::setprecision(2) << game.price << "\n";
    }
}

// Admin only: prints every active account with its type and credit
void displayActiveAccounts(const Users& currentUser, const std::vector<Users*>& accounts) {
}

// Admin only: deletes the specified user.
void deleteUser(Users& user, std::vector<std::string>& dailyTransactions) {
}

// Refunds the specified amount of credit to the specified user.
void refundUser(Users& user, double credit, std::vector<std::string>& dailyTransactions) {
}

// Adds the specified amount of credit to the specified user.
void addCreditUser(Users& user, double credit, std::vector<std::string>& dailyTransactions) {
    // Check if user is an admin.
}

bool userExists(Users& user) {
}

// Returns the account with the given username, or nullptr if not found
Users* findUser(const std::vector<Users*>& accounts, const std::string& username) {
    return nullptr;
}

// Returns the game with the given name, or nullptr if not found
Game* findGame(std::vector<Game>& availableGames, const std::string& gameName) {
    return nullptr;
}

// Returns true if the name is 1-25 characters and not already used
bool isValidGameName(const std::string& gameName, const std::vector<Game>& availableGames) {
    return false;
}

// Converts the price text to a number; returns false if invalid or over $999.99
bool parseGamePrice(const std::string& priceText, double& price) {
    return false;
}

// Builds the daily transaction line for a sell (code 03)
std::string formatSellTransaction(const Game& game) {
    return "";
}

// Builds the daily transaction line for a buy (code 04)
std::string formatBuyTransaction(const Game& game, const Users& buyer) {
    return "";
}

// Builds the daily transaction line for a delete (code 02)
std::string formatDeleteTransaction(const Users& user) {
    return "";
}

// Builds the daily transaction line for a credit refund (code 05)
std::string formatRefundCreditTransaction(double credit, const Users& user) {
    return "";
}

// Builds the daily transaction line for a credit add (code 06)
std::string formatAddCreditTransaction(double credit, const Users& user) {
    return "";
}
