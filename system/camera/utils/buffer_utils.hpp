#ifndef MVC_BUFFER_UTILS
#define MVC_BUFFER_UTILS

#include <hb_mem_mgr.h>
#include <string>
#include "file_utils.hpp"
#include "logger.hpp"

class BufferAlloc {

public:
    BufferAlloc(int32_t width, int32_t height);
    void import(const std::string& image_path);
    void release();
    hb_mem_graphic_buf_t& get_buffer();
private:
    hb_mem_graphic_buf_t graph_buf = {0};
};
#endif