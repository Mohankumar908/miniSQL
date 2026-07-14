#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <vector>
#include <string>

#include "database/Database.h"

class DatabaseManager
{
private:
    Database database;

public:
    bool createTable(
        const std::string& tableName,
        const std::vector<Column>& columns
    );
    bool insertRow(
        const std::string& tableName,
        const std::vector<std::string>& values
    );
    bool deleteRow(
        const std::string& tableName,
        const std::string& columnName,
        const std::string& value
    );

    bool updateRow(
        const std::string& tableName,
        const std::string& conditionColumn,
        const std::string& conditionValue,
        const std::string& updateColumn,
        const std::string& newValue
    );
    void selectAll(const std::string& tableName);
    
    bool dropTable(const std::string& tableName);

    bool tableExists(const std::string& tableName);

    Table* getTable(const std::string& tableName);

    std::vector<std::string> getTableNames();
};

#endif