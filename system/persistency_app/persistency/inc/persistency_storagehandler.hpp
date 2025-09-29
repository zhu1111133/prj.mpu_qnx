#ifndef PERSISTENCY_STORAGEHANDLER_HPP
#define PERSISTENCY_STORAGEHANDLER_HPP

#include <iostream>
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "ara/per/file_storage.h"

class StorageHandler
{
public:
    StorageHandler() = default;
    virtual ~StorageHandler() = default;

    int WriteToDatabase(const ara::core::String& database, const ara::core::String& key, const ara::core::String& value);
    void WriteToFile(const ara::core::StringView shortName, const ara::core::StringView filename, const ara::core::StringView message, const ara::per::OpenMode mode);
    bool ReadFromDatabase(const ara::core::StringView database, ara::core::StringView key, ara::core::String& outValue);
    //int UpdateSparePartNumber(const ara::core::String& database, const ara::core::String& sparePartNumber); // Remove if not needed
};

#endif // PERSISTENCY_STORAGEHANDLER_HPP