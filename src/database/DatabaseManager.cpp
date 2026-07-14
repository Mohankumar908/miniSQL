#include <iostream>
#include "database/DatabaseManager.h"
#include "storage/StorageManager.h"

bool DatabaseManager::createTable(
    const std::string& tableName,
    const std::vector<Column>& columns
)
{
    if(database.hasTable(tableName))
        return false;

    Table table(tableName);

    for(const auto& column : columns)
    {
        table.addColumn(column);
    }

    database.addTable(table);
    StorageManager::saveTable(table);
    return true;
}

bool DatabaseManager::insertRow(
    const std::string& tableName,
    const std::vector<std::string>& values
)
{
    Table* table = database.getTable(tableName);

    if(table == nullptr)
        return false;

    if(values.size() != table->columns.size())
        return false;

    Row row(values);

    table->addRow(row);
    StorageManager::saveTable(*table);
    return true;
}

void DatabaseManager::selectAll(
    const std::string& tableName
)
{
    Table* table = database.getTable(tableName);

    if(table == nullptr)
    {
        std::cout << "Table not found.\n";
        return;
    }

    table->printRows();
}

bool DatabaseManager::dropTable(const std::string& tableName)
{
    if(!database.hasTable(tableName))
        return false;

    database.removeTable(tableName);
    StorageManager::deleteTableFiles(tableName);
    return true;
}

bool DatabaseManager::tableExists(const std::string& tableName)
{
    return database.hasTable(tableName);
}

Table* DatabaseManager::getTable(const std::string& tableName)
{
    return database.getTable(tableName);
}

std::vector<std::string> DatabaseManager::getTableNames()
{
    std::vector<std::string> tableNames;

    for(auto& pair : database.tables)
    {
        tableNames.push_back(pair.first);
    }

    return tableNames;
}

bool DatabaseManager::deleteRow(
    const std::string& tableName,
    const std::string& columnName,
    const std::string& value)
{
    Table* table = database.getTable(tableName);

    if(table == nullptr)
        return false;

    bool result =
        table->deleteRow(columnName, value);

    if(result)
    {
        StorageManager::saveTable(*table);
    }

    return result;
}

bool DatabaseManager::updateRow(
    const std::string& tableName,
    const std::string& conditionColumn,
    const std::string& conditionValue,
    const std::string& updateColumn,
    const std::string& newValue
)
{
    Table* table = database.getTable(tableName);

    if(table == nullptr)
        return false;

    bool result = table->updateRow(
        conditionColumn,
        conditionValue,
        updateColumn,
        newValue
    );

    if(result)
    {
        StorageManager::saveTable(*table);
    }

    return result;
}