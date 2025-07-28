
// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include <gmock/gmock.h>

class IamFlatcfgReaderMock
{
public:
    static IamFlatcfgReaderMock *IamFlatcfgReaderMockPtr;
    IamFlatcfgReaderMock()
    {
        IamFlatcfgReaderMockPtr = this;
    }
    ~IamFlatcfgReaderMock()
    {
        IamFlatcfgReaderMockPtr = nullptr;
    }

    MOCK_METHOD0(ReadEcuCfgConfig, bool());
    MOCK_METHOD0(IslocalComAccessControlEnabled, bool());
    MOCK_METHOD0(IsRemoteComAccessControlEnabled, bool());
};
