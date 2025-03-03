#include "HexFileParser.h"
#include <time.h>

#include <vector>


void ShowData(const char* data, size_t size)
{
    printf("=================================================================\n");
    for(int i = 0;  i < size; i++)
    {
        printf("%02x ", (uint8_t)data[i]);
    }

    printf("\n");
}

static const char* file_url = "./DASY_APL_GACA18Y.hex";

void BatchTest(HexFileParser_Intel* parser, size_t batch_size, size_t cycle);
void BatchTestWithVector(HexFileParser_Intel* parser, size_t batch_size, size_t cycle);

int main()
{

    FileLoader fl1;
    fl1.LoadFile(file_url);

    //const char* content = fl1.GetContent();
    //size_t size = fl1.GetVolume();
    //HexFileParser_Intel parser;
    //parser.ParseData(content, size);

    HexFileParser_Intel parser(&fl1);

    printf("addr = %04X, vol = %04X\n", parser.GetAddress(), parser.GetVolume());

    //BatchTest(&parser, 32, 405504);
    
    //BatchTest(&parser, 1024 * 1024, 13);
    BatchTestWithVector(&parser, 32, 10);

}

void BatchTest(HexFileParser_Intel* parser, size_t batch_size, size_t cycle)
{
    char* buff = (char*)calloc(batch_size, sizeof(char));
    for(int i = 0; i < cycle; i++)
    {
        int rtn_size = parser->GetDataRecord(buff, batch_size);
        ShowData(buff, rtn_size);
    }

    free(buff);
}

void BatchTestWithVector(HexFileParser_Intel* parser, size_t batch_size, size_t cycle)
{
    std::vector<char> buff_v(batch_size);
    char* buff = buff_v.data(); 
    for(int i = 0; i < cycle; i++)
    {
        int rtn_size = parser->GetDataRecord(buff, batch_size);
        ShowData(buff_v.data(), rtn_size);
    }

}