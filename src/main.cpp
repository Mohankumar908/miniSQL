#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <sstream>
#include "model/Column.h"
#include "utils/StringUtils.h"

#include "database/DatabaseManager.h"

int main()
{
    DatabaseManager dbManager;

    std::string query;

    std::cout << "====================================\n";
    std::cout << "         Welcome to MiniSQL\n";
    std::cout << "====================================\n";

    while(true)
    {
        std::cout << "\nMiniSQL > ";

        std::getline(std::cin, query);

        std::string upperQuery = query;

        std::transform(
            upperQuery.begin(),
            upperQuery.end(),
            upperQuery.begin(),
            ::toupper
        );

        if(upperQuery == "EXIT" || upperQuery == "EXIT;")
        {
            std::cout << "Goodbye!\n";
            break;
        }

        if(upperQuery == "SHOW TABLES" || upperQuery == "SHOW TABLES;")
        {
            auto tables = dbManager.getTableNames();

            if(tables.empty())
            {
                std::cout << "No tables found.\n";
            }
            else
            {
                for(const auto& table : tables)
                {
                    std::cout << table << std::endl;
                }
            }

            continue;
        }
if(upperQuery.find("CREATE TABLE") == 0)
{
    size_t openBracket = query.find('(');
    size_t closeBracket = query.find(')');

    if(openBracket == std::string::npos ||
       closeBracket == std::string::npos)
    {
        std::cout << "Invalid CREATE TABLE syntax.\n";
        continue;
    }

    std::string tableName =
        query.substr(
            12,
            openBracket - 12
        );

    tableName = StringUtils::trim(tableName);

    std::string columnSection =
        query.substr(
            openBracket + 1,
            closeBracket - openBracket - 1
        );

    std::stringstream ss(columnSection);

    std::string columnDef;

    std::vector<Column> columns;

    while(std::getline(ss, columnDef, ','))
    {
        columnDef = StringUtils::trim(columnDef);

        std::stringstream columnStream(columnDef);

        std::string columnName;
        std::string columnType;

        columnStream >> columnName >> columnType;

        columns.push_back(
            Column(columnName, columnType)
        );
    }

    if(dbManager.createTable(tableName, columns))
    {
        std::cout
            << "Table created successfully.\n";
    }
    else
    {
        std::cout
            << "Table already exists.\n";
    }

    continue;
}

if(upperQuery.find("INSERT INTO") == 0)
{
    size_t valuesPos = upperQuery.find("VALUES");

    if(valuesPos == std::string::npos)
    {
        std::cout << "Invalid INSERT syntax.\n";
        continue;
    }

    std::string tableName =
        query.substr(
            11,
            valuesPos - 11
        );

    tableName = StringUtils::trim(tableName);

    size_t openBracket = query.find('(', valuesPos);
    size_t closeBracket = query.find(')', valuesPos);

    if(openBracket == std::string::npos ||
       closeBracket == std::string::npos)
    {
        std::cout << "Invalid INSERT syntax.\n";
        continue;
    }

    std::string valuesSection =
        query.substr(
            openBracket + 1,
            closeBracket - openBracket - 1
        );

    std::stringstream ss(valuesSection);

    std::string value;

    std::vector<std::string> values;

    while(std::getline(ss, value, ','))
    {
        value = StringUtils::trim(value);

        if(!value.empty() &&
           value.front() == '\'' &&
           value.back() == '\'')
        {
            value =
                value.substr(
                    1,
                    value.size() - 2
                );
        }

        values.push_back(value);
    }

    if(dbManager.insertRow(tableName, values))
    {
        std::cout
            << "1 row inserted.\n";
    }
    else
    {
        std::cout
            << "Insert failed.\n";
    }

    continue;
}

if(upperQuery.find("SELECT * FROM") == 0)
{
    std::string tableName =
        query.substr(13);

    tableName =
        StringUtils::trim(tableName);

    if(!tableName.empty() &&
       tableName.back() == ';')
    {
        tableName.pop_back();
    }

    tableName =
        StringUtils::trim(tableName);

    dbManager.selectAll(tableName);

    continue;
}

if(upperQuery.find("DROP TABLE") == 0)
{
    std::string tableName =
        query.substr(10);

    tableName =
        StringUtils::trim(tableName);

    if(!tableName.empty() &&
       tableName.back() == ';')
    {
        tableName.pop_back();
    }

    tableName =
        StringUtils::trim(tableName);

    if(dbManager.dropTable(tableName))
    {
        std::cout
            << "Table dropped successfully.\n";
    }
    else
    {
        std::cout
            << "Table not found.\n";
    }

    continue;
}

if(upperQuery.find("DELETE FROM") == 0)
{
    size_t wherePos =
        upperQuery.find("WHERE");

    if(wherePos == std::string::npos)
    {
        std::cout << "Invalid DELETE syntax.\n";
        continue;
    }

    std::string tableName =
        query.substr(
            11,
            wherePos - 11
        );

    tableName =
        StringUtils::trim(tableName);

    std::string condition =
        query.substr(wherePos + 5);

    if(!condition.empty() &&
       condition.back() == ';')
    {
        condition.pop_back();
    }

    size_t equalPos =
        condition.find('=');

    if(equalPos == std::string::npos)
    {
        std::cout << "Invalid condition.\n";
        continue;
    }

    std::string columnName =
        StringUtils::trim(
            condition.substr(0, equalPos)
        );

    std::string value =
        StringUtils::trim(
            condition.substr(equalPos + 1)
        );

    if(!value.empty() &&
       value.front() == '\'' &&
       value.back() == '\'')
    {
        value =
            value.substr(
                1,
                value.size() - 2
            );
    }

    if(dbManager.deleteRow(
            tableName,
            columnName,
            value))
    {
        std::cout
            << "1 row deleted.\n";
    }
    else
    {
        std::cout
            << "No matching row found.\n";
    }

    continue;
}

if(upperQuery.find("UPDATE") == 0)
{
    size_t setPos = upperQuery.find("SET");
    size_t wherePos = upperQuery.find("WHERE");

    if(setPos == std::string::npos ||
       wherePos == std::string::npos)
    {
        std::cout << "Invalid UPDATE syntax.\n";
        continue;
    }

    std::string tableName =
        StringUtils::trim(
            query.substr(6, setPos - 6)
        );

    std::string setPart =
        StringUtils::trim(
            query.substr(
                setPos + 3,
                wherePos - setPos - 3
            )
        );

    std::string wherePart =
        StringUtils::trim(
            query.substr(wherePos + 5)
        );

    if(!wherePart.empty() &&
       wherePart.back() == ';')
    {
        wherePart.pop_back();
    }

    size_t setEqual = setPart.find('=');
    size_t whereEqual = wherePart.find('=');

    if(setEqual == std::string::npos ||
       whereEqual == std::string::npos)
    {
        std::cout << "Invalid UPDATE syntax.\n";
        continue;
    }

    std::string updateColumn =
        StringUtils::trim(
            setPart.substr(0, setEqual)
        );

    std::string newValue =
        StringUtils::trim(
            setPart.substr(setEqual + 1)
        );

    std::string conditionColumn =
        StringUtils::trim(
            wherePart.substr(0, whereEqual)
        );

    std::string conditionValue =
        StringUtils::trim(
            wherePart.substr(whereEqual + 1)
        );

    if(!newValue.empty() &&
       newValue.front() == '\'' &&
       newValue.back() == '\'')
    {
        newValue =
            newValue.substr(
                1,
                newValue.size() - 2
            );
    }

    if(!conditionValue.empty() &&
       conditionValue.front() == '\'' &&
       conditionValue.back() == '\'')
    {
        conditionValue =
            conditionValue.substr(
                1,
                conditionValue.size() - 2
            );
    }

    if(dbManager.updateRow(
            tableName,
            conditionColumn,
            conditionValue,
            updateColumn,
            newValue))
    {
        std::cout << "1 row updated.\n";
    }
    else
    {
        std::cout << "No matching row found.\n";
    }

    continue;
}
        std::cout << "Unknown command.\n";
    }

    return 0;
}