#! /usr/bin/env bash

stty -echoctl

trap : SIGINT

rm -rf "./FrontEnd/phase2/transaction_days/day_$1"
mkdir "./FrontEnd/phase2/transaction_days/day_$1"

./FrontEnd/phase2/frontend ./FrontEnd/phase2/data/users.txt ./FrontEnd/phase2/data/games.txt ./FrontEnd/phase2/data/collection.txt "./FrontEnd/phase2/transaction_days/day_$1/session_1.atf"

# Runs the Front end
for i in {2..5}; do
    echo "Starting Session $i of Day $1:"

    # Adds 4 random completed transactions to the user's session
    python3 ./FrontEnd/phase3/outputs/outputs_session_merger.py "$1" "$i"
#     ./FrontEnd/phase2/frontend ./FrontEnd/phase2/data/users.txt ./FrontEnd/phase2/data/games.txt ./FrontEnd/phase2/data/collection.txt "./FrontEnd/phase2/transactions/session$i.atf" <<EOF
# login
# admin
# create
# test
# FS
# logout
# EOF
done

trap - SIGINT

# Runs the Back end
python3 ./BackEnd/phase4/sqa/__main__.py