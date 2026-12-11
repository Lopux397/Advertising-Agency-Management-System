#pragma once
#include <stdexcept>
#include <string>
class AuthenticationException : public std::runtime_error
{ public: explicit AuthenticationException(const std::string& message) : std::runtime_error(message) {} };
