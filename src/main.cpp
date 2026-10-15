// ============================================================================
// main.cpp - Game Distribution System, Front End (CSCI 3060U, Phase 2 prototype)
//
// Intention: a point-of-purchase terminal for buying and selling games. It reads
// one transaction command per line from the terminal and runs it, starting with
// "login" and ending with "logout".
//
// Input files (read from the working directory):
//   current_user_accounts.txt  - read at login
//   available_games.txt        - read after a successful login
//   game_collection.txt        - read after a successful login
// Input stream: commands and their answers, one per line, from standard input.
// Output: prompts and messages on standard output; at logout the file
//   daily_transactions.txt lists every transaction made in the session.
//
// How to run (from the project root, where the input files are):
//   g++ -std=c++11 -Wall -Wextra src/main.cpp src/functions.cpp src/classes.cpp -o frontend
//   ./frontend < test_login_accepted/admin/success/input.txt
//
// Files: main.cpp (this loop), functions.h/.cpp (transactions, files, helpers),
//        classes.h/.cpp (User types, Game, OwnedGame, Session).
// ============================================================================
#include <iostream>
#include <string>

#include "classes.h"
#include "functions.h"

int main() {
    Session session;
    std::string command;

    std::cout << "Welcome to the Game Distribution System.\n";
    while (true) {
        std::cout << "Enter a command:\n";
        if (!readInputLine(command)) {
            break;
        }
        processCommand(session, command);
    }
    return 0;
}
