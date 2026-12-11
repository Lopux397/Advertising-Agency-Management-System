#pragma once
#include <stdexcept>
#include <string>
class AuthorizationException : public std::runtime_error
{ public: explicit AuthorizationException(const std::string& message) : std::runtime_error(message) {} };
