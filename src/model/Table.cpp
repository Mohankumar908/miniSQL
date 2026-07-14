#include <iostream>
#include <iomanip>
#include "model/Table.h"

Table::Table(const std::string& tableName)
{
    this->tableName = tableName;
}

void Table::addColumn(const Column& column)
{
    columns.push_back(column);
}

void Table::addRow(const Row& row)
{
    rows.push_back(row);
}

int Table::getColumnIndex(const std::string& columnName) const
{
    for (size_t i = 0; i < columns.size(); i++)
    {
        if (columns[i].name == columnName)
            return static_cast<int>(i);
    }

    return -1;
}

void Table::printSchema() const
{
    std::cout << "\nTable: " << tableName << "\n";

    for(const auto& column : columns)
    {
        std::cout << column.name
                  << " "
                  << column.type
                  << std::endl;
    }
}

void Table::printRows() const
{
    if(rows.empty())
    {
        std::cout << "Empty table.\n";
        return;
    }

    // Print headers
    for(const auto& column : columns)
    {
        std::cout << std::setw(15)
                  << column.name;
    }

    std::cout << "\n";

    // Print separator
    for(size_t i = 0; i < columns.size(); i++)
    {
        std::cout << std::setw(15)
                  << "--------------";
    }

    std::cout << "\n";

    // Print rows
    for(const auto& row : rows)
    {
        for(const auto& value : row.values)
        {
            std::cout << std::setw(15)
                      << value;
        }

        std::cout << "\n";
    }
}

bool Table::deleteRow(
    const std::string& columnName,
    const std::string& value)
{
    int columnIndex = getColumnIndex(columnName);

    if(columnIndex == -1)
        return false;

    for(auto it = rows.begin(); it != rows.end(); ++it)
    {
        if(it->values[columnIndex] == value)
        {
            rows.erase(it);
            return true;
        }
    }

    return false;
}

bool Table::updateRow(
    const std::string& conditionColumn,
    const std::string& conditionValue,
    const std::string& updateColumn,
    const std::string& newValue
)
{
    int conditionIndex = getColumnIndex(conditionColumn);
    int updateIndex = getColumnIndex(updateColumn);

    if(conditionIndex == -1 || updateIndex == -1)
        return false;

    for(auto& row : rows)
    {
        if(row.values[conditionIndex] == conditionValue)
        {
            row.values[updateIndex] = newValue;
            return true;
        }
    }

    return false;
}