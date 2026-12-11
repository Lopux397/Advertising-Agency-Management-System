#pragma once

#include <stdexcept>

class AuthorizationException : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};
