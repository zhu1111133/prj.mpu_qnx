#pragma once

#include <ara/core/string_view.h>

// ---------------------------------------------------------------------------
// Forward declarations of free functions called by PersistencyApp::Run()
// (defined in persistency.cpp and linked into the test binary)
// ---------------------------------------------------------------------------
int WriteToDatabase(const ara::core::String& database,
                    const ara::core::String& key,
                    const ara::core::String& value);

int UpdateSparePartNumber(const ara::core::String& database,
                          const ara::core::String& sparePartNumber);

void WriteToFile(ara::core::StringView shortName,
                 ara::core::StringView filename,
                 ara::core::StringView message,
                 ara::per::OpenMode mode);

bool ReadFromDatabase(ara::core::StringView database,
                      ara::core::StringView key);

// ---------------------------------------------------------------------------
// PersistencyApp — declarations only.
//
// Method bodies stay in persistency.cpp so the linker resolves calls there.
// This ensures code coverage is measured against persistency.cpp's code,
// not a duplicate inline copy in the test translation unit.
// ---------------------------------------------------------------------------
namespace Executable {

class PersistencyApp
{
public:
    explicit PersistencyApp(const ara::core::StringView& root_ctx);
    void Init() const;
    void Run();
};

}  // namespace Executable
