// test_helpers.h
//
// This file has all the stuff that every test program needs, so we don't have to
// copy and paste it into every single test.
//
// How one test case works:
//   1. We read input.txt (the stuff a person would type in).
//   2. We pretend to be the front end: we print the welcome message, ask for commands,
//      log the person in, and call the real functions from functions.h
//      (buyGame, sellGame, listAvailableGames, displayActiveAccounts).
//   3. Everything that gets printed goes into output/output.txt, and when the person
//      logs out the daily transaction file goes into output/daily_transactions.txt.
//   4. Then we compare those two files with the ones in expected_output/.
//      If they are the same the test PASSES, if not it FAILS.
//
// NOTE: login, logout and the "Enter a command:" loop in here are just a stand-in
// so we can test buy, sell, list and display accounts. The real userLogin() and
// userLogout() in functions.h are not finished yet. create, delete, addcredit and
// refund are not done yet either, so we just say they're not ready.

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cstdio>

#include "../functions.h"

// These keep count of how many cases passed and failed in this test program.
// (global variables, so every function can see them)
int casesPassed = 0;
int casesFailed = 0;

// Everything we want to know about one test (one folder like tests/Buy/test_add_funds)
struct TestInfo {
    string category;      // like "Buy" or "Sell"
    string testName;      // like "test_add_funds"
    string functionName;  // the function in functions.h that is being tested
    string purpose;       // what the test is checking, in plain words
    string folder;        // where the test's folder is
};

// Gives back the folder part of a file path.
// Example: "tests/Buy/test_add_funds/test_add_funds.cpp" gives "tests/Buy/test_add_funds"
// We use this with __FILE__ (the path of the .cpp file) so the test can find its own folder.
string folderOf(string filePath) {
    int lastSlash = -1;
    for (int i = 0; i < filePath.size(); i++) {
        if (filePath[i] == '/' || filePath[i] == '\\') {
            lastSlash = i;
        }
    }
    if (lastSlash == -1) {
        return ".";
    }
    return filePath.substr(0, lastSlash);
}

// Chops the spaces off the end of some text. The data files use lots of spaces
// to line things up, so "seller_sam      " needs to become "seller_sam".
string trimRight(string text) {
    while (text.size() > 0 && (text[text.size() - 1] == ' ' || text[text.size() - 1] == '\r')) {
        text = text.substr(0, text.size() - 1);
    }
    return text;
}

// Reads a whole file into one string. If the file isn't there we just get "".
// We throw away any "\r" so files saved on Windows and Linux compare the same,
// and we ignore extra blank lines at the very end.
string readWholeFile(string path) {
    ifstream file(path.c_str());
    string everything = "";
    string line;
    while (getline(file, line)) {
        if (line.size() > 0 && line[line.size() - 1] == '\r') {
            line = line.substr(0, line.size() - 1);
        }
        everything = everything + line + "\n";
    }
    while (everything.size() > 0 && everything[everything.size() - 1] == '\n') {
        everything = everything.substr(0, everything.size() - 1);
    }
    return everything;
}

// Reads current_user_accounts.txt. Each line looks like:  player_one      FS 000200.00
// The username is the first 15 letters, then the 2 letter type, then the credit.
void loadAccounts(string path, vector<Users*>& accounts) {
    ifstream file(path.c_str());
    string line;
    while (getline(file, line)) {
        line = trimRight(line);
        if (line.substr(0, 3) == "END" || line.size() < 19) {
            break;   // END means there are no more accounts
        }
        string name = trimRight(line.substr(0, 15));
        string type = line.substr(16, 2);
        double credit = atof(line.substr(19).c_str());

        // make the right kind of account depending on the type code
        if (type == "AA") {
            accounts.push_back(new Admin(name, "", "", credit));
        } else if (type == "FS") {
            accounts.push_back(new RegularUser(name, "", "", credit));
        } else if (type == "BS") {
            accounts.push_back(new StandardBuyer(name, "", "", credit));
        } else if (type == "SS") {
            accounts.push_back(new StandardSeller(name, "", "", credit));
        }
    }
}

// Reads available_games.txt. Each line looks like:  Space Raiders              seller_sam      020.00
// The game name is the first 26 letters, then the seller (15 letters), then the price.
void loadGames(string path, vector<Game>& games) {
    ifstream file(path.c_str());
    string line;
    while (getline(file, line)) {
        line = trimRight(line);
        if (line.substr(0, 3) == "END" || line.size() < 43) {
            break;
        }
        string name = trimRight(line.substr(0, 26));
        string seller = trimRight(line.substr(27, 15));
        double price = atof(line.substr(43).c_str());
        games.push_back(Game(name, seller, "", price, false));
    }
}

// Reads game_collection.txt. Each line looks like:  Pixel Quest                buyer_bea
// It says which person owns which game, so we add the game to that person's collection.
void loadCollections(string path, vector<Users*>& accounts) {
    ifstream file(path.c_str());
    string line;
    while (getline(file, line)) {
        line = trimRight(line);
        if (line.substr(0, 3) == "END" || line.size() < 28) {
            break;
        }
        string gameName = trimRight(line.substr(0, 26));
        string owner = trimRight(line.substr(27));
        Users* user = findUser(accounts, owner);
        if (user != nullptr) {
            user->gameCollection.push_back(Game(gameName, "", owner, 0.0, false));
        }
    }
}

// Writes the daily transaction file when someone logs out.
// First all the transactions from the session, then the "00" end of session line.
void writeDailyTransactionFile(string path, Users* user, vector<string>& dailyTransactions) {
    ofstream file(path.c_str());
    for (int i = 0; i < dailyTransactions.size(); i++) {
        file << dailyTransactions[i] << "\n";
    }
    file << "00 " << padRight(user->name, 15) << " " << user->getTypeCode() << " "
         << zeroPadMoney(user->credit, 9) << "\n";
}

// Pretends to be the whole front end for one run.
// cin and cout are already pointed at the input and output files when this is called.
void runSession(string dataFolder, string dailyTransactionPath) {
    // load everything from the data files in the project folder
    vector<Users*> accounts;
    vector<Game> games;
    vector<string> dailyTransactions;
    loadAccounts(dataFolder + "/current_user_accounts.txt", accounts);
    loadGames(dataFolder + "/available_games.txt", games);
    loadCollections(dataFolder + "/game_collection.txt", accounts);

    Users* currentUser = nullptr;   // nobody is logged in yet

    cout << "Welcome to the Game Distribution System." << endl;

    // keep asking for commands until the input runs out
    while (true) {
        cout << "Enter a command:" << endl;
        string command;
        if (!readLine(command)) {
            break;   // no more input, so the program ends
        }

        // if nobody is logged in, the only thing you're allowed to do is login
        if (currentUser == nullptr) {
            if (command == "login") {
                cout << "Enter username:" << endl;
                string name;
                readLine(name);
                Users* user = findUser(accounts, name);
                if (user == nullptr) {
                    cout << "Error: User " << name << " does not exist." << endl;
                } else {
                    currentUser = user;
                    dailyTransactions.clear();
                    cout << "Login successful. Welcome " << user->name << " (" << getTypeName(user) << ")." << endl;
                }
            } else {
                cout << "Error: You must log in first." << endl;
            }
            continue;
        }

        // somebody is logged in, so figure out what command they typed
        if (command == "login") {
            cout << "Error: You are already logged in." << endl;
        } else if (command == "logout") {
            writeDailyTransactionFile(dailyTransactionPath, currentUser, dailyTransactions);
            dailyTransactions.clear();
            currentUser = nullptr;
            cout << "Logout successful. Daily transaction file written." << endl;
        } else if (command == "buy") {
            buyGame(currentUser, accounts, games, dailyTransactions);
        } else if (command == "sell") {
            sellGame(currentUser, games, dailyTransactions);
        } else if (command == "list") {
            listAvailableGames(games);
        } else if (command == "accounts") {
            displayActiveAccounts(currentUser, accounts);
        } else if (command == "create" || command == "delete" || command == "addcredit" || command == "refund") {
            cout << "Error: " << command << " is not written yet." << endl;
        } else {
            cout << "Error: Unknown command " << command << "." << endl;
        }
    }

    // clean up all the accounts we made with new
    for (int i = 0; i < accounts.size(); i++) {
        delete accounts[i];
    }
}

// Finds the first line where two texts are different, so we can show what went wrong.
string firstDifference(string expected, string actual) {
    stringstream expectedStream(expected);
    stringstream actualStream(actual);
    string expectedLine;
    string actualLine;
    int lineNumber = 1;
    while (true) {
        bool gotExpected = (bool)getline(expectedStream, expectedLine);
        bool gotActual = (bool)getline(actualStream, actualLine);
        if (!gotExpected && !gotActual) {
            return "";
        }
        if (!gotExpected) {
            expectedLine = "(nothing)";
        }
        if (!gotActual) {
            actualLine = "(nothing)";
        }
        if (expectedLine != actualLine) {
            return "line " + to_string(lineNumber) + ": expected \"" + expectedLine + "\" but got \"" + actualLine + "\"";
        }
        lineNumber++;
    }
}

// Runs one case, like admin/success, and prints if it passed or failed.
// accountType is admin, full_standard, buy_standard or sell_standard.
// whichCase is success or failure.
bool runCase(TestInfo info, string accountType, string whichCase) {
    string caseFolder = info.folder + "/" + accountType + "/" + whichCase;
    string dataFolder = info.folder + "/../../../..";   // the project folder with the .txt data files

    string inputPath = caseFolder + "/input.txt";
    string outputPath = caseFolder + "/output/output.txt";
    string dailyTransactionPath = caseFolder + "/output/daily_transactions.txt";

    // get rid of old results so they can't make a test pass by accident
    remove(outputPath.c_str());
    remove(dailyTransactionPath.c_str());

    ifstream inputFile(inputPath.c_str());
    ofstream outputFile(outputPath.c_str());
    string note = "";
    bool passed = false;

    if (!inputFile.is_open()) {
        note = "could not open " + inputPath;
    } else if (!outputFile.is_open()) {
        note = "could not write to " + outputPath + " (does the output folder exist?)";
    } else {
        // Point cin at input.txt and cout at output.txt, so the functions
        // read and print to the files instead of the keyboard and screen.
        streambuf* oldCin = cin.rdbuf(inputFile.rdbuf());
        streambuf* oldCout = cout.rdbuf(outputFile.rdbuf());

        runSession(dataFolder, dailyTransactionPath);

        // put cin and cout back to normal
        cout.flush();
        cin.rdbuf(oldCin);
        cout.rdbuf(oldCout);
        cin.clear();   // cin hit the end of the file, so reset it for the next case
        outputFile.close();

        // now compare what we got with what we expected
        string expectedOutput = readWholeFile(caseFolder + "/expected_output/output.txt");
        string actualOutput = readWholeFile(outputPath);
        string expectedTransactions = readWholeFile(caseFolder + "/expected_output/daily_transactions.txt");
        string actualTransactions = readWholeFile(dailyTransactionPath);

        if (expectedOutput != actualOutput) {
            note = "output.txt " + firstDifference(expectedOutput, actualOutput);
        } else if (expectedTransactions != actualTransactions) {
            note = "daily_transactions.txt " + firstDifference(expectedTransactions, actualTransactions);
        } else {
            passed = true;
        }
    }

    if (passed) {
        casesPassed++;
    } else {
        casesFailed++;
    }

    // This line is for the PDF report script. The | splits up the pieces.
    cout << "RESULT|" << info.category << "|" << info.testName << "|" << info.functionName << "|"
         << info.purpose << "|" << accountType << "|" << whichCase << "|"
         << (passed ? "PASS" : "FAIL") << "|" << note << endl;

    // and this line is easy for a person to read
    cout << "  " << (passed ? "PASS" : "FAIL") << "  " << info.testName << "  " << accountType << "/" << whichCase;
    if (!passed) {
        cout << "  -> " << note;
    }
    cout << endl;

    return passed;
}

// Prints the title before the cases run
void startTests(TestInfo info) {
    cout << endl << "=== " << info.category << " / " << info.testName << " (" << info.functionName << ") ===" << endl;
}

// Prints how many cases passed and gives back the number that failed
// (main returns this, so 0 means everything passed)
int finishTests(TestInfo info) {
    cout << "  " << casesPassed << " passed, " << casesFailed << " failed" << endl;
    return casesFailed;
}
