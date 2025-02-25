#ifndef HEX_FILE_PARSER_H_
#define HEX_FILE_PARSER_H_

#include <sys/mman.h>
#include <fcntl.h>
#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

#include <string>

class FileLoader
{

    public:
        int LoadFile(const char* file);
        void UnloadFile();

        const char* GetContent() const {return fl_raw_data_ptr_;}
        size_t GetVolume() const {return fl_raw_data_size_;}
    private:
        
        const char* fl_raw_data_ptr_;
        size_t fl_raw_data_size_;

};



class HexFileParser
{
    public:
        uint32_t GetAddress() const {return parser_addr_;}
        uint32_t GetVolume() const {return parser_volume_;}

        virtual void ParseData(const FileLoader* loader) = 0;
        virtual const char* GetDataRecord(uint8_t* size) = 0;
        virtual int GetDataRecord(char* buffer, size_t size) = 0;
    protected:
        uint32_t parser_addr_;                                  //start address
        uint32_t parser_volume_;                                //total data size

        const char* parser_raw_ptr_;
        size_t parser_raw_size_;

};

enum IntelHexRecordType
{
    INTEL_RT_DATA = 0x00,
    INTEL_RT_END_OF_FILE = 0x01,
    INTEL_RT_EXTENDED_SEG_ADDR = 0x02,
    INTEL_RT_START_SEG_ADDR = 0x03,
    INTEL_RT_EXTEND_LINEAR_ADDR = 0x04,
    INTEL_RT_START_LINEAR_ADDR = 0x05
};

struct IntelHexRecord
{
    uint8_t ihr_bytes_count;
    uint16_t ihr_addr_offset;
    uint8_t ihr_record_type;
    char ihr_data[255];
    uint8_t ihr_checksum;
};

class HexFileParser_Intel : public HexFileParser
{
    public:
        HexFileParser_Intel() {}
        HexFileParser_Intel(const FileLoader* loader) {ParseData(loader);}
        ~HexFileParser_Intel() {}

        /* load data into parser and quickly traveling for retriving volume information */
        virtual void ParseData(const FileLoader* loader);
        void ParseData(const char* data, size_t size);

        /* batch data will be returned based on the bytes count in data type record */
        virtual const char* GetDataRecord(uint8_t* size);

        virtual int GetDataRecord(char* buffer, size_t size);

    private:
        static const char intel_start_code_ = ':';
        static const uint8_t intel_head_size_ = 9;
        static const uint8_t intel_tail_size_ = 2;

        size_t intel_walker_;
        IntelHexRecord intel_record_;

        uint16_t intel_addr_arr_[256];
        uint32_t intel_size_arr_[256];
        uint8_t intel_addr_idx_;

        char intel_data_buff_[256];
        uint8_t intel_buff_idx0_;
        uint8_t intel_buff_idx1_;

        /* complicated check may decrease parser's efficiency, so we assert the input is valid */
        int RecordCheck(size_t start, uint16_t bytes_count);

        int ParseRecord();
        /* parse record except INTEL_RT_DATA for quickly traveling. */
        int ParseRecordWithoutData();

};



#endif