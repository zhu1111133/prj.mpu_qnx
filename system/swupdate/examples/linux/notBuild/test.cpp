#include "hexfileparseintel.hpp"
#include <time.h>
#include <vector>

using bosch::bsw::swupdate::hexparse::HexFileParser_Intel;
using bosch::bsw::swupdate::hexparse::FileLoader;

void ShowData(const char* data, uint32_t size)
{
    printf("=================================================================\n");
    for(int i = 0;  i < size; i++)
    {
        printf("%02x ", (uint8_t)data[i]);
    }

    printf("\n");
}

void BatchTest(HexFileParser_Intel* parser, uint32_t batch_size, uint32_t cycle)
{
    char* buff = (char*)calloc(batch_size, sizeof(char));
    for(int i = 0; i < cycle; i++)
    {
        int rtn_size = parser->GetDataRecord(buff, batch_size);
        ShowData(buff, rtn_size);
    }

    free(buff);
}

void BatchTestWithVector(HexFileParser_Intel* parser, uint32_t batch_size, uint32_t cycle)
{
    std::vector<char> buff_v(batch_size);
    char* buff = buff_v.data(); 
    for(int i = 0; i < cycle; i++)
    {
        int rtn_size = parser->GetDataRecord(buff, batch_size);
        ShowData(buff_v.data(), rtn_size);
    }

}

int main()
{
    printf("begin.......\n");
    FileLoader fl1;

    std::string file_url { "/cache/update/hhi2sgh/DASY_APL_GACA18Y.hex" };
    fl1.LoadFile(file_url.c_str());
    printf("after LoadFile\n");

    // //const char* content = fl1.GetContent();
    // //uint32_t size = fl1.GetVolume();
    // //HexFileParser_Intel parser;
    // //parser.ParseData(content, size);

    HexFileParser_Intel parser(&fl1);

    // printf("addr = %04X, vol = %04X\n", parser.GetAddress(), parser.GetVolume());

    // //BatchTest(&parser, 32, 405504);
    
    BatchTest(&parser, 1024 * 1024, 13);
    // BatchTestWithVector(&parser, 32, 10);

    printf("end.......\n");
    return 0;
}
