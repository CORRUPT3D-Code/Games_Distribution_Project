// ============================================================================
// functions.h - Function declarations for the Game Distribution System Front End.
//
// Intention: every action the Front End performs is a function declared here.
// There are four groups:
//   1. Command names and file names (constants)
//   2. Transaction handlers  - one per transaction (login, logout, create...)
//   3. File readers/writer   - read the three input files, write the daily file
//   4. Small helpers         - text reading and formatting used by the above
// ============================================================================
#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <memory>
#include <string>
#include <vector>

#include "classes.h"

// ---- 1. Constants ----------------------------------------------------------
// Transaction commands typed by the user, one per line.
const std::string COMMAND_LOGIN = "login";
const std::string COMMAND_LOGOUT = "logout";
const std::string COMMAND_CREATE = "create";
const std::string COMMAND_DELETE = "delete";
const std::string COMMAND_SELL = "sell";
const std::string COMMAND_BUY = "buy";
const std::string COMMAND_REFUND = "refund";
const std::string COMMAND_ADD_CREDIT = "addcredit";
const std::string COMMAND_LIST = "list";
const std::string COMMAND_DISPLAY_ACCOUNTS = "displayaccounts";   // added Oct 6

// Files read and written by the Front End (all in the working directory).
const std::string USER_ACCOUNTS_FILE = "current_user_accounts.txt";
const std::string AVAILABLE_GAMES_FILE = "available_games.txt";
const std::string GAME_COLLECTION_FILE = "game_collection.txt";
const std::string DAILY_TRANSACTION_FILE = "daily_transactions.txt";

// Transaction codes written at the start of each daily transaction line.
const std::string CODE_CREATE = "01";
const std::string CODE_DELETE = "02";
const std::string CODE_SELL = "03";
const std::string CODE_BUY = "04";
const std::string CODE_REFUND = "05";
const std::string CODE_ADD_CREDIT = "06";
const std::string CODE_END_OF_SESSION = "00";

// Field widths used by the fixed-length file formats.
const int USERNAME_FIELD_WIDTH = 15;
const int GAME_NAME_FIELD_WIDTH = 26;
const int CREDIT_FIELD_WIDTH = 9;
const int PRICE_FIELD_WIDTH = 6;

// ---- 2. Transaction handlers -----------------------------------------------
// Decides what to do with one command typed by the user. Rejects commands that
// are not allowed (not logged in, already logged in, wrong account type) and
// otherwise calls the matching handler below.
void processCommand(Session& session, const std::string& command);

void handleLogin(Session& session);           // asks for a username, starts the session
void handleLogout(Session& session);          // writes the daily transaction file, ends the session
void handleCreate(Session& session);          // admin: adds a new user account
void handleDelete(Session& session);          // admin: removes a user account   (not yet implemented)
void handleSell(Session& session);            // puts a game up for sale        (not yet implemented)
void handleBuy(Session& session);             // buys a game from a seller      (not yet implemented)
void handleRefund(Session& session);          // admin: moves credit seller->buyer (not yet implemented)
void handleAddCredit(Session& session);       // adds credit to an account      (not yet implemented)
void handleList(Session& session);            // prints the games available for purchase
void handleDisplayAccounts(Session& session); // admin: prints every active account

// ---- 3. File reading and writing -------------------------------------------
// Each reader returns an empty list if its file cannot be opened.
std::vector<std::unique_ptr<User> > readUserAccountsFile(const std::string& fileName);
std::vector<Game> readAvailableGamesFile(const std::string& fileName);
std::vector<OwnedGame> readGameCollectionFile(const std::string& fileName);
void writeDailyTransactionFile(const std::string& fileName, const Session& session);

// ---- 4. Helpers ------------------------------------------------------------
bool readInputLine(std::string& line);                        // reads a line, drops any '\r'; false at end of input
bool isPrivilegedCommand(const std::string& command);         // create, delete, refund, displayaccounts
std::unique_ptr<User> createUserFromTypeCode(const std::string& typeCode,
                                             const std::string& username,
                                             double credit);  // null if the code is unknown
std::string typeNameToTypeCode(const std::string& typeName);  // "admin" -> "AA"; "" if unknown
std::string formatUserTransactionLine(const std::string& transactionCode,
                                      const User& user);      // lines 00, 01, 02, 06
std::string formatCreditField(double credit);                 // 500 -> "000500.00"
std::string formatMoney(double amount);                       // 20 -> "$20.00"
std::string padRight(const std::string& text, int width);     // left-justified, space filled
std::string trimTrailingSpaces(const std::string& text);

#endif
