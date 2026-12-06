#pragma once

#include <stdexcept>

class InputFormatException : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};
