#ifndef ROW_H
#define ROW_H

#include <vector>
#include <string>

class Row
{
public:
    std::vector<std::string> values;

    Row() = default;

    Row(const std::vector<std::string>& values);
};

#endif