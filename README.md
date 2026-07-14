# MiniSQL

MiniSQL is a lightweight SQL database engine built entirely in C++.

## Features

- CREATE TABLE
- INSERT
- SELECT
- UPDATE
- DELETE
- DROP TABLE
- SHOW TABLES
- File-based Storage

## Tech Stack

- C++17
- STL
- File Handling
- Object-Oriented Programming


## Execution commands (cd MINISQL)

1]  g++ -std=c++17 -Iinclude src/main.cpp src/model/*.cpp src/database/*.cpp src/parser/*.cpp src/executor/*.cpp src/storage/*.cpp src/utils/*.cpp -o MiniSQL.exe

2]  .\MiniSQL.exe
