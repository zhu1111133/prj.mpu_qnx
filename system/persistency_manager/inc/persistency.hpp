/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================
// -------------------------------------------------------------------------------------------------
// NOTE:
// This file is intentionally introduced as a placeholder to facilitate the bring-up of the
// ara::per application and its associated integration tests.
//
// The current implementation reflects an early-stage design with only minimal functionality
// enabled. Consequently, the code is preliminary in nature and does not yet conform to the
// defined coding standards and quality guidelines.
//
// Static analysis and quality checks for this file may be disregarded at this stage.
// -------------------------------------------------------------------------------------------------
#pragma once

#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/per/file_storage.h>

extern const ara::core::String shortNameDB;
extern const ara::core::String shortNameF;
extern const ara::core::String shortNameDB2;

int WriteToDatabase(const ara::core::String &database,
					const ara::core::String &key,
					const ara::core::String &value);

int UpdateSparePartNumber(const ara::core::String &database,
						  const ara::core::String &sparePartNumber);

void WriteToFile(const ara::core::StringView shortName,
				 const ara::core::StringView filename,
				 const ara::core::StringView message,
				 const ara::per::OpenMode mode);

bool ReadFromDatabase(const ara::core::StringView database,
					  ara::core::StringView key);

namespace Executable
{
class PersistencyApp
{
public:
	PersistencyApp(const ara::core::StringView &root_ctx);
	void Init() const;
	void Run();
};
} // namespace Executable
