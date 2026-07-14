#include "storage/StorageManager.h"
#include <cstdio>
#include <fstream>

bool StorageManager::saveTable(const Table& table)
{
    std::string metaFile =
        "data/" + table.tableName + ".meta";

    std::string dataFile =
        "data/" + table.tableName + ".csv";

    // Save schema
    std::ofstream meta(metaFile);

    for(const auto& column : table.columns)
    {
        meta << column.name
             << " "
             << column.type
             << "\n";
    }

    meta.close();

    // Save rows
    std::ofstream data(dataFile);

    for(const auto& row : table.rows)
    {
        for(size_t i = 0; i < row.values.size(); i++)
        {
            data << row.values[i];

            if(i != row.values.size() - 1)
                data << ",";
        }

        data << "\n";
    }

    data.close();

    return true;
}

bool StorageManager::deleteTableFiles(
    const std::string& tableName)
{
    std::string metaFile =
        "data/" + tableName + ".meta";

    std::string dataFile =
        "data/" + tableName + ".csv";

    std::remove(metaFile.c_str());
    std::remove(dataFile.c_str());

    return true;
}