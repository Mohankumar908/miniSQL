#ifndef TABLE_H
#define TABLE_H

#include <string>
#include <vector>

#include "Column.h"
#include "Row.h"

class Table
{
public:
    std::string tableName;

    std::vector<Column> columns;

    std::vector<Row> rows;

    Table() = default;

    Table(const std::string& tableName);

    void addColumn(const Column& column);

    void addRow(const Row& row);

    int getColumnIndex(const std::string& columnName) const;

    void printSchema() const;

    void printRows() const;

    bool deleteRow(const std::string& columnName,
               const std::string& value);

    bool updateRow(
        const std::string& conditionColumn,
        const std::string& conditionValue,
        const std::string& updateColumn,
        const std::string& newValue
    );
};

#endif