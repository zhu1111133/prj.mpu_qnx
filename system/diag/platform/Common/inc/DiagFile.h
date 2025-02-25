#ifndef DIAG_FILE_H
#define DIAG_FILE_H

#include <fstream>

class DiagFile
{

public:
    DiagFile(std::string name, std::ios::open_mode mode);
    ~DiagFile();
    bool open();
    bool close();
    uint32_t read();
    uint32_t write();
    uint32_t size();
private:
    std::fstream mHandler;
    std::string mName;
    std::ios::open_mode mMode;
};


#endif  // DIAG_FILE_H
