#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <memory>

using String = std::string;
using namespace std;

bool fileExists(const String& fileName)
{
    if (fileName.length() == 0) {
        return false;
    }

    std::ifstream ifs(fileName.c_str());
    return ifs.good();
}

bool dirExists(const String& dir)
{
    DIR* dp = opendir(dir.c_str());
    if (dp != nullptr) {
        auto ignored = closedir(dp); /*PRQA S 4741 ++*/
        static_cast<void>(ignored);
        return true;
    }
    return false;
}

void deleteFile(const String& fileName)
{
    int32_t r = remove(fileName.c_str());
    static_cast<void>(r);
}

bool createDir(const String& dir)
{
    return mkdir(dir.c_str(), 0777) == 0; /*PRQA S 3600 ++*/
}

class Download
{
public:
    void diagCreateFile();
    void diagTransferData(uint32_t length);

private:
    std::fstream m_fs;
};

void Download::diagCreateFile()
{
    String filePath{"./update.zip"};

    if (m_fs.is_open()) {
        m_fs.flush();
        m_fs.close();
        m_fs.clear();
        cout << "file already open, close" << endl;
    }

    if (fileExists(filePath)) {
        deleteFile(filePath);
        cout << "file already exit, delete " << filePath << endl;
        filePath = "./update.zip";
    }

    m_fs.open(filePath.c_str(), std::fstream::out | std::fstream::binary | std::fstream::ate);
    cout << "create file:" << filePath.c_str() << endl;
}

void Download::diagTransferData(uint32_t length)
{
    vector<uint8_t> diagTransferDataReq(length * 1024, '1');
    if (m_fs.is_open()) {
        m_fs.write(reinterpret_cast<const char*>(diagTransferDataReq.data()), static_cast<std::streamsize>(diagTransferDataReq.size()));
    }
    else {
        cout << "file is not open" << endl;
    }
}

int main(int argc, char** argv)
{
    Download d;

    int c = std::stoi(argv[1]);
    int length = std::stoi(argv[2]);
    uint32_t round = 4 * 1024 * 1024 / length;
    cout << "length: " << length << " K" << endl;
    cout << "round: " << round << endl;

    if (c == 1) {
        d.diagCreateFile();
        for (uint32_t i = 0; i < round / 2; i++) {
            d.diagTransferData(length);
        }
    }

    d.diagCreateFile();
    for (uint32_t i = 0; i < round; i++) {
        d.diagTransferData(length);
    }

    // Download d1;
    // d1.diagCreateFile();
    // for (uint32_t i = 0; i < round; i++) {
    //     d1.diagTransferData();
    // }
}
