#pragma once

#include <gmock/gmock.h>
#include <fstream>
class BaseFstreamMock {
 public:
    ~BaseFstreamMock() = default;

    virtual bool is_open() = 0;
    virtual std::ifstream &read(char *s, std::streamsize n) = 0;
    // virtual bool eof() = 0;
};

class FstreamMock : public BaseFstreamMock {
 public:
    FstreamMock() = default;
    ~FstreamMock() = default;
    MOCK_METHOD(bool, is_open, ());
    // MOCK_METHOD(bool, eof, ());
    MOCK_METHOD(std::ifstream &, read, (char *s, std::streamsize n), ());

    static FstreamMock *getInstance() {
        static FstreamMock fstream_mock_obj;
        return &fstream_mock_obj;
    }
};
