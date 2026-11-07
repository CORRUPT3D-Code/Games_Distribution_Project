#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include <cstdio>
#include <fmt/core.h>

#include "classes.h"

void setUserName(string& name) {
    cout << "Enter your name: ";
    getline(cin, name);
}

void setUserEmail(string& email) {
    cout << "Enter your email: ";
    getline(cin, email);
}

void setUserPassword(string& password) {
    cout << "Enter your password: ";
    getline(cin, password);
}

const int MAX_GAME_NAME_LENGTH = 25;
const double MAX_GAME_PRICE = 999.99;
const string SELL_TRANSACTION_CODE = "03";
const string BUY_TRANSACTION_CODE = "04";

// Builds the daily transaction line for a sell (code 03)
string formatSellTransaction(const Game* game, const Users* buyer, const Users* seller) {
    return fmt::format("User {} has sold {} to {}.", seller->name, game->name, buyer->name);
}

// Builds the daily transaction line for a buy (code 04)
string formatBuyTransaction(const Game* game, const Users* buyer, const Users* seller) {
    return fmt::format("User {} has bought {} from {}.", buyer->name, game->name, seller->name);
}

// Builds the daily transaction line for a delete (code 02)
string formatDeleteTransaction(const Users* user, const Admin* admin) {
    return fmt::format("User {} has been deleted by administrator {}.", user->name, admin->name);
}

// Builds the daily transaction line for a credit refund (code 05)
string formatRefundCreditTransaction(double credit, const Users* user) {
    return fmt::format("Credit amount {} has been refunded to {}'s account.", credit, user->name);
}

// Builds the daily transaction line for a credit add (code 06)
string formatAddCreditTransaction(double credit, const Users* user) {
    return fmt::format("Credit amount {} has been added to {}'s account.", credit, user->name);
}

bool userExists(Users* user, const vector<Users*>& accounts) {

    // Adapted From:
    // Answer: https://stackoverflow.com/a/3450906
    // User: https://stackoverflow.com/users/147845/you
    return std::find(accounts.begin(), accounts.end(), user) != accounts.end();

}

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
void sellGame(Users* seller, vector<Game>& availableGames, vector<string>& dailyTransactions) {
}

// Asks for a game name and seller, then buys the game for the current user
void buyGame(Users* buyer, vector<Users*>& accounts, vector<Game>& availableGames, vector<string>& dailyTransactions) {
}

// Prints every game available for purchase
void listAvailableGames(vector<Game>& availableGames) {
    cout << "Games available for purchase:\n";
    for (const Game& game : availableGames) {
        if (game.listedThisSession) {
            continue;   // new games aren't for sale until the next session
        }
        cout << game.name << " - sold by " << game.sellerUsername << " - $"
                  << fixed << setprecision(2) << game.price << "\n";
    }
}

// Admin only: prints every active account with its type and credit
void displayActiveAccounts(const Users* currentUser, const vector<Users*>& accounts) {
}

// Admin only: deletes the specified user.
bool deleteUser(Users* user, Admin* admin, FILE* dailyTransactions, vector<Users*>& accounts) {
    if (admin->getTypeCode() == "admin") {
        if (admin->name == user->name) {
            cerr << fmt::format("ERROR: Administrator {} is attempting to delete themselves.", admin->name) << std::endl;
            exit(1);
        };
        if (!userExists(user, accounts)) {
            cerr << fmt::format("ERROR: User {} does not exist.", user->name) << std::endl;
            exit(1);
        }
        for (int i = 0; i < accounts.size() + 1; i++) {
            if (accounts[i]->name == user->name) {
                accounts.erase(accounts.begin() + i);
                break;
            }
        }

        // Adapted From: https://www.geeksforgeeks.org/cpp/cpp-program-to-create-a-temporary-file/
        // And:
        // Answer: https://stackoverflow.com/a/347959
        // User: https://stackoverflow.com/users/34509
        fputs(formatDeleteTransaction(user, admin).c_str(), dailyTransactions);

        return true;
    } else {
        cerr << fmt::format("ERROR: Administrator {} is not actually an administrator.", admin->name) << std::endl;
        exit(1);
    }
}

// Refunds the specified amount of credit to the specified user.
void refundUser(Users* user, double credit, vector<string>& dailyTransactions) {
}

// Adds the specified amount of credit to the specified user.
void addCreditUser(Users* user, double credit, vector<string>& dailyTransactions) {
    // Check if user is an admin.
}

// Returns the account with the given username, or nullptr if not found
Users* findUser(const vector<Users*>& accounts, const string& username) {
    for (Users* user : accounts) {
        if (user->name == username) return user;
    }
    return nullptr;
}

// Returns the game with the given name, or nullptr if not found
Game* findGame(std::vector<Game>& availableGames, const string& gameName) {
    return nullptr;
}

// Returns true if the name is 1-25 characters and not already used
bool isValidGameName(const string& gameName, const vector<Game>& availableGames) {
    return false;
}

// Converts the price text to a number; returns false if invalid or over $999.99
bool parseGamePrice(const string& priceText, double& price) {
    return false;
}
