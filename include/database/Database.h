#ifndef DATABASE_H
#define DATABASE_H

#include <unordered_map>
#include <string>

#include "model/Table.h"

class Database
{
public:
    std::unordered_map<std::string, Table> tables;

    bool hasTable(const std::string& tableName) const;

    void addTable(const Table& table);

    void removeTable(const std::string& tableName);

    Table* getTable(const std::string& tableName);
};

#endif