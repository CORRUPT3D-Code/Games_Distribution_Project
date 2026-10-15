// ============================================================================
// functions.cpp - Function definitions for the Game Distribution System Front End.
// See functions.h for the grouping of the functions in this file.
// ============================================================================
#include "functions.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

// ============================================================================
// 2. Transaction handlers
// ============================================================================

// Rejects a command that is not allowed right now, otherwise runs its handler.
// Input: the session state and one command line.  Output: the handler's
// terminal output, or one "Error: ..." line.
void processCommand(Session& session, const std::string& command) {
    if (!session.isLoggedIn()) {
        if (command == COMMAND_LOGIN) {
            handleLogin(session);
        } else {
            std::cout << "Error: You must log in first.\n";
        }
        return;
    }

    const User& currentUser = *session.getCurrentUser();

    if (command == COMMAND_LOGIN) {
        std::cout << "Error: You are already logged in.\n";
    } else if (isPrivilegedCommand(command) && !currentUser.isAdmin()) {
        std::cout << "Error: " << command
                  << " is a privileged transaction (admin only).\n";
    } else if (command == COMMAND_SELL && !currentUser.canSell()) {
        std::cout << "Error: " << currentUser.getTypeName()
                  << " accounts cannot sell games.\n";
    } else if (command == COMMAND_BUY && !currentUser.canBuy()) {
        std::cout << "Error: " << currentUser.getTypeName()
                  << " accounts cannot buy games.\n";
    } else if (command == COMMAND_LOGOUT) {
        handleLogout(session);
    } else if (command == COMMAND_CREATE) {
        handleCreate(session);
    } else if (command == COMMAND_DELETE) {
        handleDelete(session);
    } else if (command == COMMAND_SELL) {
        handleSell(session);
    } else if (command == COMMAND_BUY) {
        handleBuy(session);
    } else if (command == COMMAND_REFUND) {
        handleRefund(session);
    } else if (command == COMMAND_ADD_CREDIT) {
        handleAddCredit(session);
    } else if (command == COMMAND_LIST) {
        handleList(session);
    } else if (command == COMMAND_DISPLAY_ACCOUNTS) {
        handleDisplayAccounts(session);
    } else {
        std::cout << "Error: Unknown command " << command << ".\n";
    }
}

// login: reads the accounts file, asks for a username, and if the user exists
// reads the games files and starts the session.
void handleLogin(Session& session) {
    session.setUsers(readUserAccountsFile(USER_ACCOUNTS_FILE));

    std::cout << "Enter username:\n";
    std::string username;
    if (!readInputLine(username)) {
        return;
    }

    User* user = session.findUser(username);
    if (user == nullptr) {
        std::cout << "Error: User " << username << " does not exist.\n";
        return;
    }

    session.setAvailableGames(readAvailableGamesFile(AVAILABLE_GAMES_FILE));
    session.setGameCollection(readGameCollectionFile(GAME_COLLECTION_FILE));
    session.logIn(user);
    std::cout << "Login successful. Welcome " << user->getUsername()
              << " (" << user->getTypeName() << ").\n";
}

// logout: records the end-of-session line, writes the daily transaction file
// and ends the session.
void handleLogout(Session& session) {
    session.recordTransaction(
        formatUserTransactionLine(CODE_END_OF_SESSION, *session.getCurrentUser()));
    writeDailyTransactionFile(DAILY_TRANSACTION_FILE, session);
    session.logOut();
    std::cout << "Logout successful. Daily transaction file written.\n";
}

// create (admin): asks for a new username and a user type, adds the user with
// zero credit and records the transaction.
void handleCreate(Session& session) {
    std::cout << "Enter new username:\n";
    std::string username;
    if (!readInputLine(username)) {
        return;
    }
    if (username.length() > static_cast<size_t>(MAX_USERNAME_LENGTH)) {
        std::cout << "Error: Username must be at most " << MAX_USERNAME_LENGTH
                  << " characters.\n";
        return;
    }
    if (username == "END") {
        std::cout << "Error: END is a reserved username.\n";
        return;
    }
    if (session.findUser(username) != nullptr) {
        std::cout << "Error: Username " << username << " already exists.\n";
        return;
    }

    std::cout << "Enter user type (admin, full-standard, buy-standard, sell-standard):\n";
    std::string typeName;
    if (!readInputLine(typeName)) {
        return;
    }
    std::unique_ptr<User> newUser =
        createUserFromTypeCode(typeNameToTypeCode(typeName), username, 0.0);
    if (newUser == nullptr) {
        std::cout << "Error: Invalid user type " << typeName << ".\n";
        return;
    }

    session.recordTransaction(formatUserTransactionLine(CODE_CREATE, *newUser));
    session.addUser(std::move(newUser));
    std::cout << "User " << username << " created.\n";
}

// Not yet implemented transactions. Each will follow the prompts and messages
// of its Phase 1 requirements tests.
// TODO delete: ask username; reject unknown user or current user; remove the
//   user and their games for sale; record CODE_DELETE line.
void handleDelete(Session& session) {
    (void)session;
    std::cout << "Error: delete is not implemented yet.\n";
}

// TODO sell: ask game name and price; reject empty/long/duplicate names and bad
//   or too-high prices; record CODE_SELL line.
void handleSell(Session& session) {
    (void)session;
    std::cout << "Error: sell is not implemented yet.\n";
}

// TODO buy: ask game name and seller; reject unknown game, wrong seller,
//   already owned and insufficient funds; move credit; record CODE_BUY line.
void handleBuy(Session& session) {
    (void)session;
    std::cout << "Error: buy is not implemented yet.\n";
}

// TODO refund: ask buyer, seller and amount; reject unknown users, bad amounts
//   and a seller with too little credit; move credit; record CODE_REFUND line.
void handleRefund(Session& session) {
    (void)session;
    std::cout << "Error: refund is not implemented yet.\n";
}

// TODO addcredit: admin asks amount and username, standard asks amount only;
//   reject bad amounts and anything over MAX_CREDIT_PER_SESSION (use
//   Session::getCreditAddedThisSession); record CODE_ADD_CREDIT line.
void handleAddCredit(Session& session) {
    (void)session;
    std::cout << "Error: addcredit is not implemented yet.\n";
}

// list: prints every game available for purchase, one per line.
void handleList(Session& session) {
    std::cout << "Games available for purchase:\n";
    for (const Game& game : session.getAvailableGames()) {
        std::cout << game.getName() << " - sold by " << game.getSellerUsername()
                  << " - " << formatMoney(game.getPrice()) << "\n";
    }
}

// displayaccounts (admin, new Oct 6): prints every active account with its
// type and credit. Prints only; nothing is added to the daily transaction file.
void handleDisplayAccounts(Session& session) {
    std::cout << "Active accounts:\n";
    for (const auto& user : session.getUsers()) {
        std::cout << user->getUsername() << " - " << user->getTypeName()
                  << " - " << formatMoney(user->getCredit()) << "\n";
    }
}

// ============================================================================
// 3. File reading and writing
// ============================================================================

// Reads current_user_accounts.txt (28-character lines, ending with "END").
std::vector<std::unique_ptr<User> > readUserAccountsFile(const std::string& fileName) {
    std::vector<std::unique_ptr<User> > users;
    std::ifstream file(fileName.c_str());
    std::string line;
    while (std::getline(file, line)) {
        std::string username = trimTrailingSpaces(line.substr(0, USERNAME_FIELD_WIDTH));
        if (username == "END") {
            break;
        }
        std::string typeCode = line.substr(USERNAME_FIELD_WIDTH + 1, 2);
        double credit = std::stod(line.substr(USERNAME_FIELD_WIDTH + 4, CREDIT_FIELD_WIDTH));
        std::unique_ptr<User> user = createUserFromTypeCode(typeCode, username, credit);
        if (user != nullptr) {
            users.push_back(std::move(user));
        }
    }
    return users;
}

// Reads available_games.txt (49-character lines, ending with "END").
std::vector<Game> readAvailableGamesFile(const std::string& fileName) {
    std::vector<Game> games;
    std::ifstream file(fileName.c_str());
    std::string line;
    const int sellerStart = GAME_NAME_FIELD_WIDTH + 1;
    const int priceStart = sellerStart + USERNAME_FIELD_WIDTH + 1;
    while (std::getline(file, line)) {
        std::string gameName = trimTrailingSpaces(line.substr(0, GAME_NAME_FIELD_WIDTH));
        if (gameName == "END") {
            break;
        }
        std::string sellerUsername =
            trimTrailingSpaces(line.substr(sellerStart, USERNAME_FIELD_WIDTH));
        double price = std::stod(line.substr(priceStart, PRICE_FIELD_WIDTH));
        games.push_back(Game(gameName, sellerUsername, price));
    }
    return games;
}

// Reads game_collection.txt (42-character lines, ending with "END").
std::vector<OwnedGame> readGameCollectionFile(const std::string& fileName) {
    std::vector<OwnedGame> collection;
    std::ifstream file(fileName.c_str());
    std::string line;
    const int ownerStart = GAME_NAME_FIELD_WIDTH + 1;
    while (std::getline(file, line)) {
        std::string gameName = trimTrailingSpaces(line.substr(0, GAME_NAME_FIELD_WIDTH));
        if (gameName == "END") {
            break;
        }
        std::string ownerUsername =
            trimTrailingSpaces(line.substr(ownerStart, USERNAME_FIELD_WIDTH));
        collection.push_back(OwnedGame(gameName, ownerUsername));
    }
    return collection;
}

// Writes every transaction line recorded in the session, one per line.
void writeDailyTransactionFile(const std::string& fileName, const Session& session) {
    std::ofstream file(fileName.c_str());
    for (const std::string& transactionLine : session.getTransactionLines()) {
        file << transactionLine << "\n";
    }
}

// ============================================================================
// 4. Helpers
// ============================================================================

// Reads one line from the terminal. Returns false when the input has ended.
bool readInputLine(std::string& line) {
    if (!std::getline(std::cin, line)) {
        return false;
    }
    if (!line.empty() && line[line.length() - 1] == '\r') {
        line.erase(line.length() - 1);
    }
    return true;
}

// True for the transactions only an admin may use.
bool isPrivilegedCommand(const std::string& command) {
    return command == COMMAND_CREATE || command == COMMAND_DELETE ||
           command == COMMAND_REFUND || command == COMMAND_DISPLAY_ACCOUNTS;
}

// Builds the User subclass that matches a two-letter type code.
std::unique_ptr<User> createUserFromTypeCode(const std::string& typeCode,
                                             const std::string& username,
                                             double credit) {
    if (typeCode == "AA") {
        return std::unique_ptr<User>(new AdminUser(username, credit));
    }
    if (typeCode == "FS") {
        return std::unique_ptr<User>(new FullStandardUser(username, credit));
    }
    if (typeCode == "BS") {
        return std::unique_ptr<User>(new BuyStandardUser(username, credit));
    }
    if (typeCode == "SS") {
        return std::unique_ptr<User>(new SellStandardUser(username, credit));
    }
    return nullptr;
}

// Converts the type name typed during create into its two-letter code.
std::string typeNameToTypeCode(const std::string& typeName) {
    if (typeName == "admin") return "AA";
    if (typeName == "full-standard") return "FS";
    if (typeName == "buy-standard") return "BS";
    if (typeName == "sell-standard") return "SS";
    return "";
}

// Builds "XX_UUUUUUUUUUUUUUU_TT_CCCCCCCCC" (spaces for '_'), used by the
// create, delete, add credit and end-of-session lines.
std::string formatUserTransactionLine(const std::string& transactionCode,
                                      const User& user) {
    return transactionCode + " " + padRight(user.getUsername(), USERNAME_FIELD_WIDTH) +
           " " + user.getTypeCode() + " " + formatCreditField(user.getCredit());
}

// Formats a credit amount as a zero-filled 9-character field, e.g. "000500.00".
std::string formatCreditField(double credit) {
    std::ostringstream field;
    field << std::fixed << std::setprecision(2) << std::setfill('0')
          << std::setw(CREDIT_FIELD_WIDTH) << credit;
    return field.str();
}

// Formats an amount for the terminal, e.g. "$20.00".
std::string formatMoney(double amount) {
    std::ostringstream text;
    text << "$" << std::fixed << std::setprecision(2) << amount;
    return text.str();
}

// Left-justifies text in a field of the given width, filling with spaces.
std::string padRight(const std::string& text, int width) {
    std::string padded = text;
    if (padded.length() < static_cast<size_t>(width)) {
        padded.append(width - padded.length(), ' ');
    }
    return padded;
}

// Removes the space fill from the end of a fixed-width field.
std::string trimTrailingSpaces(const std::string& text) {
    size_t lastNonSpace = text.find_last_not_of(' ');
    if (lastNonSpace == std::string::npos) {
        return "";
    }
    return text.substr(0, lastNonSpace + 1);
}
