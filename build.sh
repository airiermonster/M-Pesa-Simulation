#!/usr/bin/env bash
# Build and (optionally) run the M-Pesa Simulation on Linux or macOS.
#
# Usage:
#   ./build.sh        # compile only
#   ./build.sh run    # compile and run

set -euo pipefail

cd "$(dirname "$0")"

echo "Compiling M-Pesa Simulation..."
g++ -std=c++17 -Wall -Wextra -O2 \
    -o mpesa_sim \
    main.cpp menu.cpp transactions.cpp userdata.cpp utils.cpp network.cpp

echo "Compilation successful!"

if [[ "${1:-}" == "run" ]]; then
    echo "Running M-Pesa Simulation..."
    exec ./mpesa_sim
fi
