#include "MockDir.hpp"

MockDir::MockDir()
{
    MockDir::mPtr = this;
}

MockDir::~MockDir()
{
    MockDir::mPtr = nullptr;
}

MockDir* MockDir::mPtr = nullptr;

extern "C"
{
    DIR *opendir (const char *__name)
    {
        return MockDir::mPtr->opendir(__name);
    }

    struct dirent *readdir (DIR *__dirp)
    {
        return MockDir::mPtr->readdir(__dirp);
    }

    int closedir (DIR *__dirp)
    {
        return MockDir::mPtr->closedir(__dirp);
    }

}
