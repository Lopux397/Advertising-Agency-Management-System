#pragma once

#include <stdexcept>

class EntityNotFoundException : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};