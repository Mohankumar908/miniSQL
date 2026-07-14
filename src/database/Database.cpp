#include "database/Database.h"

bool Database::hasTable(const std::string& tableName) const
{
    return tables.find(tableName) != tables.end();
}

void Database::addTable(const Table& table)
{
    tables[table.tableName] = table;
}

void Database::removeTable(const std::string& tableName)
{
    tables.erase(tableName);
}

Table* Database::getTable(const std::string& tableName)
{
    auto it = tables.find(tableName);

    if (it == tables.end())
        return nullptr;

    return &(it->second);
}