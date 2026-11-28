#pragma once

#include <ios>

class FileOperationException : public std::ios_base::failure
{
public:
    using std::ios_base::failure::failure;
};