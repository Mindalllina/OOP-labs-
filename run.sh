#!/bin/bash
# запуск: ./run.sh Lab2
cd "$(dirname "$0")/$1" && g++ -std=c++17 -o app *.cpp && ./app
