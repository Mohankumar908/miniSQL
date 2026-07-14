#ifndef COLUMN_H
#define COLUMN_H

#include <string>

class Column
{
public:
    std::string name;
    std::string type;

    Column() = default;

    Column(const std::string& name, const std::string& type);
};

#endif