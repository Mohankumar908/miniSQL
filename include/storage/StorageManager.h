#ifndef STORAGE_MANAGER_H
#define STORAGE_MANAGER_H

#include "model/Table.h"

class StorageManager
{
public:
    static bool saveTable(const Table& table);
    static bool deleteTableFiles(const std::string& tableName);
};

#endif