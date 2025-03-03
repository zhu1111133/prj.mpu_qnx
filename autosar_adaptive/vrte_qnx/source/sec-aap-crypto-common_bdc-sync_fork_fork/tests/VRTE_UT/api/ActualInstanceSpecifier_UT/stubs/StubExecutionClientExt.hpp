#pragma once

namespace bosch
{
namespace vrte
{
namespace exm
{

extern bool getProcessIdentifierWillReturnNull;

// Declare an object of this type to make GetProcessIdentifier return nullptr
struct GetProcessIdentifierWillReturnNull
{
    GetProcessIdentifierWillReturnNull()
    {
        getProcessIdentifierWillReturnNull = true;
    }
    ~GetProcessIdentifierWillReturnNull()
    {
        getProcessIdentifierWillReturnNull = false;
    }
};

extern bool getProcessIdentifierWillReturnEmptyString;

// Declare an object of this type to make GetProcessIdentifier return an empty string
struct GetProcessIdentifierWillReturnEmptyString
{
    GetProcessIdentifierWillReturnEmptyString()
    {
        getProcessIdentifierWillReturnEmptyString = true;
    }
    ~GetProcessIdentifierWillReturnEmptyString()
    {
        getProcessIdentifierWillReturnEmptyString = false;
    }
};

extern bool getProcessIdentifierWillReturnInvalidIspec;

// Declare an object of this type to make GetProcessIdentifier return an invalid instance spec
struct GetProcessIdentifierWillReturnInvalidIspec
{
    GetProcessIdentifierWillReturnInvalidIspec()
    {
        getProcessIdentifierWillReturnInvalidIspec = true;
    }
    ~GetProcessIdentifierWillReturnInvalidIspec()
    {
        getProcessIdentifierWillReturnInvalidIspec = false;
    }
};

} // namespace exm
} // namespace vrte
} // namespace bosch
