#include "HexFileParser.h"


int HexFileParser_Intel::RecordCheck(size_t start, uint16_t bytes_count)
{
    if(parser_raw_ptr_[start] != intel_start_code_) {return -1;}

    size_t record_tail = start + intel_head_size_ + bytes_count * 2 + intel_tail_size_;
    if(record_tail > parser_raw_size_) {return -1;}
}

void HexFileParser_Intel::ParseData(const char* data, size_t size)
{
    parser_raw_ptr_ = data;
    parser_raw_size_ = size;
    intel_walker_ = 0;

    intel_addr_idx_ = 0;

    for(int i = 0; i < 255; i++) {intel_size_arr_[i] = 0; intel_addr_arr_[i] = 0;}
    
    while(ParseRecordWithoutData() >= 0) {}

    parser_addr_ = (uint32_t)intel_addr_arr_[1] << 16;
    parser_volume_ = 0;
    for(int i = 0; i <= intel_addr_idx_; i++) 
    {
        parser_volume_ += intel_size_arr_[i];
    }

    intel_walker_ = 0;
    intel_buff_idx0_ = intel_buff_idx1_ = 0;
    //ParseRecord();
}

void HexFileParser_Intel::ParseData(const FileLoader* loader)
{
    parser_raw_ptr_ = loader->GetContent();
    parser_raw_size_ = loader->GetVolume();
    intel_walker_ = 0;

    intel_addr_idx_ = 0;

    for(int i = 0; i < 255; i++) {intel_size_arr_[i] = 0; intel_addr_arr_[i] = 0;}
    
    while(ParseRecordWithoutData() >= 0) {}

    parser_addr_ = (uint32_t)intel_addr_arr_[1] << 16;
    parser_volume_ = 0;
    for(int i = 0; i <= intel_addr_idx_; i++) 
    {
        parser_volume_ += intel_size_arr_[i];
    }

    intel_walker_ = 0;
    intel_buff_idx0_ = intel_buff_idx1_ = 0;
    //ParseRecord();
}


int HexFileParser_Intel::ParseRecordWithoutData()
{
    if(intel_walker_ < parser_raw_size_)
    {
        intel_record_.ihr_bytes_count = (uint8_t)std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + 1, 2), NULL, 16);
        intel_record_.ihr_addr_offset = (uint16_t)std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + 3, 4), NULL, 16);
        intel_record_.ihr_record_type = (uint8_t)std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + 7, 2), NULL, 16);

        intel_record_.ihr_checksum = (uint8_t)std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + intel_head_size_ + intel_record_.ihr_bytes_count * 2, 2), NULL, 16);
    }
    else
    {
        return -1;
    }

    if(intel_record_.ihr_record_type == IntelHexRecordType::INTEL_RT_EXTEND_LINEAR_ADDR)
    {
        int data_idx = 0;
        for(int i = 0; i < intel_record_.ihr_bytes_count * 2; i += 2)
        {
            intel_record_.ihr_data[data_idx++] = (uint8_t)std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + intel_head_size_ + i, 2), NULL, 16);
        }

        uint16_t addr = ((uint16_t)intel_record_.ihr_data[0] << 8) + intel_record_.ihr_data[1];
        intel_addr_arr_[++intel_addr_idx_] = addr;


    }
    else if(intel_record_.ihr_record_type == IntelHexRecordType::INTEL_RT_DATA)
    {
        intel_size_arr_[intel_addr_idx_] += (intel_record_.ihr_bytes_count);
    }

    intel_walker_ += (intel_head_size_ + intel_record_.ihr_bytes_count * 2 + intel_tail_size_);
    while(intel_walker_ < parser_raw_size_)
    {
        if(parser_raw_ptr_[intel_walker_] ==  intel_start_code_)
        {
            break;
        }

        intel_walker_++;
    }

    return 0;
}

int HexFileParser_Intel::ParseRecord()
{

    if(intel_walker_ < parser_raw_size_)
    {
        intel_record_.ihr_bytes_count = (uint8_t)std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + 1, 2), NULL, 16);
        intel_record_.ihr_addr_offset = (uint16_t)std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + 3, 4), NULL, 16);
        intel_record_.ihr_record_type = (uint8_t)std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + 7, 2), NULL, 16);

        int data_idx = 0;
        for(int i = 0; i < intel_record_.ihr_bytes_count * 2; i += 2)
        {
            intel_record_.ihr_data[data_idx++] = (uint8_t)std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + intel_head_size_ + i, 2), NULL, 16);
        }

        intel_record_.ihr_checksum = (uint8_t)std::stoi(std::string(parser_raw_ptr_ + intel_walker_ + intel_head_size_ + intel_record_.ihr_bytes_count * 2, 2), NULL, 16);
    }
    else
    {
        return -1;
    }

    intel_walker_ += (intel_head_size_ + intel_record_.ihr_bytes_count * 2 + intel_tail_size_);
    while(intel_walker_ < parser_raw_size_)
    {
        if(parser_raw_ptr_[intel_walker_] ==  intel_start_code_)
        {
            break;
        }

        intel_walker_++;
    }
 /*
    printf("INFO: count = %02X, offset = %04X, type = %02X, checksum = %02X, data = ", intel_record_.ihr_bytes_count, intel_record_.ihr_addr_offset, intel_record_.ihr_record_type, intel_record_.ihr_checksum);

    for(int i = 0; i < intel_record_.ihr_bytes_count; i++)
    {
        printf("%02X ", (uint8_t)(intel_record_.ihr_data[i]));
    }
    printf("\n");
*/
    return 0;

}

const char* HexFileParser_Intel::GetDataRecord(uint8_t* size)
{
    ParseRecord();
    while(intel_record_.ihr_record_type != IntelHexRecordType::INTEL_RT_DATA)
    {
        if(ParseRecord() < 0) {return NULL;}
    }

    *size = intel_record_.ihr_bytes_count;
    return intel_record_.ihr_data;
}


int HexFileParser_Intel::GetDataRecord(uint8_t* buffer, size_t size)
{
    int counter = 0;

    if(intel_buff_idx1_ > 0)
    {
        if(size >=  (intel_buff_idx1_ - intel_buff_idx0_))
        {
            memcpy(buffer, intel_data_buff_ + intel_buff_idx0_, intel_buff_idx1_ - intel_buff_idx0_);
            counter += intel_buff_idx1_ - intel_buff_idx0_;
            intel_buff_idx0_ = intel_buff_idx1_ = 0;
        }
        else
        {
            memcpy(buffer, intel_data_buff_ + intel_buff_idx0_, size);
            counter += size;
            intel_buff_idx0_ += size;
        }  
    }

    uint8_t batch_size = 0;
    const uint8_t* batch_data = NULL;
    while(counter < size)
    {
        batch_data = GetDataRecord(&batch_size);
        if(!batch_data) {break;}

        if(counter + batch_size < size)
        {
            memcpy(buffer + counter, batch_data, batch_size);
            counter += batch_size;
        }
        else
        {
            memcpy(buffer + counter, batch_data, size - counter);
            memcpy(intel_data_buff_, batch_data + size - counter, batch_size - size + counter);
            
            intel_buff_idx1_ = batch_size - size + counter;
            counter = size;
        }
        
    }

    return counter;
}



int FileLoader::LoadFile(const char* file)
{
    int fd = open(file, O_RDONLY);
    if(fd < 0)
    {
        printf("ERROR: failed to open file.\n");
        return -1;
    }

    fl_raw_data_size_ = lseek(fd, 0, SEEK_END);

    fl_raw_data_ptr_ = (const char*)mmap(NULL, fl_raw_data_size_, PROT_READ, MAP_SHARED, fd, 0);

    if(!fl_raw_data_ptr_)
    {
        printf("ERROR: failed to read data.\n");
        return -1;
    }

    close(fd);

}

void FileLoader::UnloadFile()
{
    munmap((void*)fl_raw_data_ptr_, fl_raw_data_size_);
    fl_raw_data_ptr_ = NULL;
    fl_raw_data_size_ = 0;
}