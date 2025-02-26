# Software Version handling

## Internals 

The component will create a file and store the Software cluster Version and the executable Version 
in it. Then the version numbers are compared and it is decided if an Update or Installation is necessary. 

Version parts (major.minor.patch.build) in the pattern of `[0-9]+\.[0-9]+\.[0-9]+\.[0-9]+`

Default file path is:
`/opt/vrte/persistent/str-aap-ara-per`

Version file pattern is:
`<PROCESS-IDENTIFIER>_version.cfg`

## Usage

``` cpp
#include "IVersionPersistency.h"

// check versions and figure out if update/install is needed
auto version = comparePersistencyVersion();
if (!version){}

if (version.Value() == EUpdateStrategy::update){}
else if (version.Value() == EUpdateStrategy::install){}
else if (version.Value() == EUpdateStrategy::invalid){}
else{}
```

## Decisions

- If the file exists but the checksum is invalid, still the fileExists-flag is set but the versions are set to invalid
- If the file does not exist, the versions are set to 0.0.0.0
- Incorrect version-parts are replaced with 0 and the version is reported as valid

## Limitations

- If compare returns invalid, it can not be distinguished which version is invalid
- Detection if a version-part could not be converted from string to number is not possible (limitation of atoll)
- If the version-part is greater than INT64_MAX, INT64_MAX is used
