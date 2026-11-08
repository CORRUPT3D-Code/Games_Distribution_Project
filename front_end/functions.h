#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdio>
#include <cstdlib>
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

// ---------------------------------------------------------------------------
// Little helper functions that buy, sell, list and display accounts use.
// They are up here so that the bigger functions further down can use them.
// ---------------------------------------------------------------------------

// Reads one line that the user typed and puts it in "line".
// Windows text files end every line with "\r\n" instead of just "\n",
// so if there is a sneaky "\r" left at the end we chop it off.
// Gives back false if there was nothing left to read.
bool readLine(string& line) {
    if (!getline(cin, line)) {
        line = "";
        return false;
    }
    if (line.size() > 0 && line[line.size() - 1] == '\r') {
        line = line.substr(0, line.size() - 1);
    }
    return true;
}

// Turns a number like 20 into the text "20.00" (always 2 decimal places, like money)
string moneyText(double amount) {
    stringstream ss;
    ss << fixed << setprecision(2) << amount;
    return ss.str();
}

// Turns a number into money text and puts zeros in front until it is "width" long.
// Example: zeroPadMoney(20, 6) gives "020.00". The transaction file needs this.
string zeroPadMoney(double amount, int width) {
    string text = moneyText(amount);
    while (text.size() < width) {
        text = "0" + text;
    }
    return text;
}

// Adds spaces to the end of the text until it is "width" long.
// Example: padRight("Bob", 6) gives "Bob   ". The transaction file needs this too.
string padRight(string text, int width) {
    while (text.size() < width) {
        text = text + " ";
    }
    return text;
}

// Gives back the long name of the account type, like "admin" or "buy-standard".
// We use the 2 letter code from the class to figure it out.
string getTypeName(const Users* user) {
    string code = user->getTypeCode();
    if (code == "AA") {
        return "admin";
    }
    if (code == "FS") {
        return "full-standard";
    }
    if (code == "BS") {
        return "buy-standard";
    }
    if (code == "SS") {
        return "sell-standard";
    }
    return "unknown";
}

// Builds the daily transaction line for a sell (code 03)
// It looks like:  03 Moon Base                  meow_meow_17    012.00
// (a sell doesn't have a buyer, so the buyer one is ignored and can be nullptr)
string formatSellTransaction(const Game* game, const Users* buyer, const Users* seller) {
    return SELL_TRANSACTION_CODE + " " + padRight(game->name, 26) + " " + padRight(seller->name, 15) + " "
           + zeroPadMoney(game->price, 6);
}

// Builds the daily transaction line for a buy (code 04)
// It looks like:  04 Space Raiders              seller_sam      buyer_bea       020.00
string formatBuyTransaction(const Game* game, const Users* buyer, const Users* seller) {
    return BUY_TRANSACTION_CODE + " " + padRight(game->name, 26) + " " + padRight(seller->name, 15) + " "
           + padRight(buyer->name, 15) + " " + zeroPadMoney(game->price, 6);
}

// Builds the daily transaction line for a delete (code 02)
string formatDeleteTransaction(const Users* deletee, const Users* deleter) {
    return fmt::format("User {} has been deleted by administrator {}.", deletee->name, deleter->name);
}

// Builds the daily transaction line for a credit refund (code 05)
string formatRefundCreditTransaction(double credit, const Users* user) {
    return fmt::format("Credit amount {} has been refunded to {}'s account.", credit, user->name);
}

// Builds the daily transaction line for a credit add (code 06)
string formatAddCreditTransaction(double credit, const Users* user) {
    return fmt::format("Credit amount {} has been added to {}'s account.", credit, user->name);
}

// Builds the daily transaction line for a delete (code 02)
string formatDeleteTransaction(const Users* user) {
    return fmt::format("User {} has been deleted.", user->name);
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
    string name, password; 

    cout << "Enter your name: ";
    getline(cin, name);

    cout << "Enter your password: ";
    getline(cin, password);

    ifstream accounts_file("front_end/tests/Login/test_login_read_accounts_file/admin/success/accounts_file.txt", ios::in);
    string accounts_file_line = "";
    vector<string> accounts;

    while (getline(accounts_file, accounts_file_line)) {
        accounts.push_back(accounts_file_line);
    }

    int found_users_count = 0;
    for (string user : accounts) {
        if (user.find(name) != string::npos) {
            found_users_count++;
        }
    }

        if (found_users_count != 0) {
            cout << fmt::format("Welcome back, {}.", name) << endl;
        }

        else {
            cout << fmt::format("{} does not appear as an existing user.",name) << endl;
        }
}

// Asks the user if they want to logout of the current session, and prints the daily transaction file upon logout.
void userLogout(string username) {
    string user_input;
    cout << fmt::format("Do you want to logout, {}? [Y/n]", username);
    getline(cin, user_input);

    if (user_input.find("Y") != string::npos) {
        cout << fmt::format("Successfully logged out! See you soon!") << endl;
    }
}

// Asks the user if they want to create a new account, then asks the user to submit required information for an account.
void createUser() {
}

// These are written further down in the file, but sell and buy need them,
// so we tell the compiler they exist right now.
Users* findUser(const vector<Users*>& accounts, const string& username);
Game* findGame(std::vector<Game>& availableGames, const string& gameName);
bool isValidGameName(const string& gameName, const vector<Game>& availableGames);
bool parseGamePrice(const string& priceText, double& price);
string formatSellTransaction(const Game* game, const Users* buyer, const Users* seller);
string formatBuyTransaction(const Game* game, const Users* buyer, const Users* seller);

// Asks for a game name and price, then puts the game up for sale
void sellGame(Users* seller, vector<Game>& availableGames, vector<string>& dailyTransactions) {
    // Step 1: buy-standard accounts are not allowed to sell anything, so stop right away
    if (!seller->canSell()) {
        cout << "Error: " << getTypeName(seller) << " accounts cannot sell games." << endl;
        return;
    }

    // Step 2: ask for the name of the game
    string gameName;
    cout << "Enter game name:" << endl;
    readLine(gameName);

    // check the name (not empty, not too long, not already used).
    // isValidGameName prints the error message for us if something is wrong.
    if (!isValidGameName(gameName, availableGames)) {
        return;
    }

    // Step 3: ask for the price
    string priceText;
    cout << "Enter price:" << endl;
    readLine(priceText);

    // turn the text into a number. parseGamePrice prints the error if it's bad
    double price = 0.0;
    if (!parseGamePrice(priceText, price)) {
        return;
    }

    // Step 4: everything is good! make the game and put it in the store.
    // listedThisSession is true because new games can't be bought until the next session.
    Game newGame(gameName, seller->name, "", price, true);
    availableGames.push_back(newGame);

    // save it for the daily transaction file (it gets written when they logout)
    dailyTransactions.push_back(formatSellTransaction(&newGame, nullptr, seller));

    cout << gameName << " is now for sale at $" << moneyText(price) << "." << endl;
}

// Asks for a game name and seller, then buys the game for the current user
void buyGame(Users* buyer, vector<Users*>& accounts, vector<Game>& availableGames, vector<string>& dailyTransactions) {
    // Step 1: sell-standard accounts are not allowed to buy, so stop right away
    if (!buyer->canBuy()) {
        cout << "Error: " << getTypeName(buyer) << " accounts cannot buy games." << endl;
        return;
    }

    // Step 2: ask what game they want
    string gameName;
    cout << "Enter game name:" << endl;
    readLine(gameName);

    // the game has to be in the store, and it can't be one that was
    // only put up for sale this session (those wait until next session)
    Game* game = findGame(availableGames, gameName);
    if (game == nullptr || game->listedThisSession) {
        cout << "Error: Game " << gameName << " is not available for purchase." << endl;
        return;
    }

    // you can't buy a game you already have
    if (buyer->ownsGame(gameName)) {
        cout << "Error: You already own " << gameName << "." << endl;
        return;
    }

    // Step 3: ask who they are buying it from
    string sellerName;
    cout << "Enter seller's username:" << endl;
    readLine(sellerName);

    // the seller has to be a real account
    Users* seller = findUser(accounts, sellerName);
    if (seller == nullptr) {
        cout << "Error: Seller " << sellerName << " does not exist." << endl;
        return;
    }

    // and the seller has to actually be the one selling this game
    if (game->sellerUsername != seller->name) {
        cout << "Error: " << sellerName << " is not selling " << gameName << "." << endl;
        return;
    }

    // Step 4: make sure the buyer has enough money
    if (buyer->credit < game->price) {
        cout << "Error: Insufficient funds. " << gameName << " costs $" << moneyText(game->price)
             << " but your balance is $" << moneyText(buyer->credit) << "." << endl;
        return;
    }

    // Step 5: everything checks out, so do the purchase!
    // take the money from the buyer and give it to the seller
    buyer->credit = buyer->credit - game->price;
    seller->credit = seller->credit + game->price;

    // put a copy of the game in the buyer's collection
    Game boughtGame = *game;
    boughtGame.buyerUsername = buyer->name;
    buyer->gameCollection.push_back(boughtGame);

    // save it for the daily transaction file
    dailyTransactions.push_back(formatBuyTransaction(game, buyer, seller));

    cout << "Purchase successful: " << gameName << " bought from " << sellerName
         << " for $" << moneyText(game->price) << "." << endl;
    cout << "$" << moneyText(game->price) << " deducted from your account. New balance: $"
         << moneyText(buyer->credit) << "." << endl;
    cout << "$" << moneyText(game->price) << " credited to " << sellerName << "." << endl;
    cout << gameName << " added to your collection." << endl;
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
    // only admins are allowed to see everyone's accounts
    if (currentUser->getTypeCode() != "AA") {
        cout << "Error: Only admin accounts can display active accounts." << endl;
        return;
    }

    // print every account, one per line, like: player_one - full-standard - $200.00
    cout << "Active accounts:" << endl;
    for (int i = 0; i < accounts.size(); i++) {
        cout << accounts[i]->name << " - " << getTypeName(accounts[i]) << " - $"
             << moneyText(accounts[i]->credit) << endl;
    }
}

// Admin only: deletes the specified user using the specified administrator.
bool deleteUser(Users* deletee, Users* deleter, FILE* dailyTransactions, vector<Users*>& accounts) {

    // Delete the user if the administrator is actually an administrator.
    if (deleter->getTypeCode() == "admin") {

        // Check if the administrator is trying to delete themselves.
        if (deleter->name == deletee->name) {
            cerr << fmt::format("ERROR: Administrator {} is attempting to delete themselves.", deleter->name) << std::endl;
            return false;
        };

        // Check if the user to be deleted actually exists.
        if (!userExists(deletee, accounts)) {
            cerr << fmt::format("ERROR: User {} does not exist.", deletee->name) << std::endl;
            return false;
        }

        // Loop through the list of user accounts and delete the user.
        for (int i = 0; i < accounts.size() + 1; i++) {
            if (accounts[i]->name == deletee->name) {
                accounts.erase(accounts.begin() + i);

                // Log the results if the user was sucessfully deleted.
                // Adapted From: https://www.geeksforgeeks.org/cpp/cpp-program-to-create-a-temporary-file/
                // And:
                // Answer: https://stackoverflow.com/a/347959
                // User: https://stackoverflow.com/users/34509
                fputs(formatDeleteTransaction(deletee, deleter).c_str(), dailyTransactions);

                break;
            }
        }

        return true;
    } else {

        // The administrator was not actually an administrator.
        cerr << fmt::format("ERROR: Administrator {} is not actually an administrator.", deleter->name) << std::endl;
        return false;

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
    // look at every account one by one
    for (Users* user : accounts) {
        if (user->name == username) return user;   // found them!
    }
    return nullptr;   // nobody has that name
}

// Returns the game with the given name, or nullptr if not found
Game* findGame(std::vector<Game>& availableGames, const string& gameName) {
    // look at every game one by one
    for (int i = 0; i < availableGames.size(); i++) {
        if (availableGames[i].name == gameName) {
            return &availableGames[i];   // found it! give back where it lives
        }
    }
    return nullptr;   // no game has that name
}

// Returns true if the name is 1-25 characters and not already used
// (if the name is bad it also prints why)
bool isValidGameName(const string& gameName, const vector<Game>& availableGames) {
    // can't be blank
    if (gameName.size() == 0) {
        cout << "Error: Game name cannot be empty." << endl;
        return false;
    }

    // can't be longer than 25 letters
    if (gameName.size() > MAX_GAME_NAME_LENGTH) {
        cout << "Error: Game name must be at most " << MAX_GAME_NAME_LENGTH << " characters." << endl;
        return false;
    }

    // no other game can have the same name (this includes games added this session)
    for (int i = 0; i < availableGames.size(); i++) {
        if (availableGames[i].name == gameName) {
            cout << "Error: A game named " << gameName << " already exists." << endl;
            return false;
        }
    }

    return true;
}

// Converts the price text to a number; returns false if invalid or over $999.99
// (if the price is bad it also prints why)
bool parseGamePrice(const string& priceText, double& price) {
    // We go through the text one letter at a time to make sure it looks like a price.
    // Allowed: an optional minus sign, some digits, and then maybe a dot with 1 or 2 digits.
    // So "15", "15.5", "15.50" and "-5.00" are ok, but "abc", "free" and "12.345" are not.
    int i = 0;
    int digitsBeforeDot = 0;
    int digitsAfterDot = 0;
    bool sawDot = false;
    bool looksOk = true;

    // a minus sign is only allowed at the very start
    if (priceText.size() > 0 && priceText[0] == '-') {
        i = 1;
    }

    while (i < priceText.size()) {
        char c = priceText[i];
        if (c >= '0' && c <= '9') {
            if (sawDot) {
                digitsAfterDot++;
            } else {
                digitsBeforeDot++;
            }
        } else if (c == '.' && !sawDot) {
            sawDot = true;
        } else {
            looksOk = false;   // some letter or symbol that doesn't belong in a price
        }
        i++;
    }

    // there has to be at least one digit before the dot
    if (digitsBeforeDot == 0) {
        looksOk = false;
    }
    // money only has 2 decimal places (and if there's a dot, something has to come after it)
    if (sawDot && (digitsAfterDot == 0 || digitsAfterDot > 2)) {
        looksOk = false;
    }

    if (!looksOk) {
        cout << "Error: Invalid price " << priceText << "." << endl;
        return false;
    }

    // now we know it's a real number, so turn the text into a double
    price = atof(priceText.c_str());

    if (price > MAX_GAME_PRICE) {
        cout << "Error: Price must be at most $" << moneyText(MAX_GAME_PRICE) << "." << endl;
        return false;
    }
    if (price <= 0) {
        cout << "Error: Price must be greater than $0.00." << endl;
        return false;
    }

    return true;
}