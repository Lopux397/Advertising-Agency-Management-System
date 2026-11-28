#pragma once

#include "../exceptions/validationException.h"

class InvalidComplexityException : public ValidationException
{
public:
    using ValidationException::ValidationException;
};