#include "buffer_utils.hpp"

BufferAlloc::BufferAlloc(int32_t width, int32_t height)
{
    const int64_t hbmem_alloc_flags = HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF | HB_MEM_USAGE_CACHED;

    int32_t ret = hb_mem_module_open();
    if (ret != 0) {
        throw std::runtime_error("Open hbmem module failed");
    }

    ret = hb_mem_alloc_graph_buf(width, height, MEM_PIX_FMT_NV12, hbmem_alloc_flags, 0, 0, &graph_buf);
    if (ret != 0) {
        throw std::bad_alloc();
    }
}

void BufferAlloc::release()
{
    int32_t ret = hb_mem_free_buf(graph_buf.fd[0]);
    if (ret != 0) {
        LogE << "something wrong occured when free common buffer, hb_mem_free_buf returns: " << ret;
    }

    ret = hb_mem_module_close();
    if (ret != 0) {
        LogE << "something wrong occured when closing hbmem, hb_mem_module_close returns: " << ret;
    }
}

void BufferAlloc::import(const std::string& image_path)
{
    int32_t ret = read_yuv420sp_file(image_path.c_str(), graph_buf.virt_addr[0], graph_buf.virt_addr[1], graph_buf.width * graph_buf.height);
    if (ret != 0) {
        throw std::runtime_error("read_yuv420sp_file failed");
    }

    ret = hb_mem_flush_buf(graph_buf.fd[0], 0, graph_buf.width * graph_buf.height * 3 /2);
    if (ret != 0) {
        throw std::runtime_error("hb_mem_flush_buf failed");
    }
}

hb_mem_graphic_buf_t& BufferAlloc::get_buffer()
{
    return graph_buf;
}