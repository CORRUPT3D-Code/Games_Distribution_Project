#! /usr/bin/env bash

stty -echoctl

trap : SIGINT

mkdir -p "./FrontEnd/phase2/transaction_days/day_$1"

make -C ./FrontEnd/phase2
./FrontEnd/phase2/frontend ./FrontEnd/phase2/data/users.txt ./FrontEnd/phase2/data/games.txt ./FrontEnd/phase2/data/collection.txt "./FrontEnd/phase2/transaction_days/day_$1/session_1.atf"

# Runs the Front end
for i in {2..5}; do
    echo "Starting Session $i of Day $1:"

    # Adds 4 random completed transactions to the user's session
    python3 ./FrontEnd/phase3/outputs/outputs_session_merger.py "$1" "$i"
done

trap - SIGINT

# Runs the Back end
python3 ./BackEnd/phase4/sqa/__main__.py "$1"