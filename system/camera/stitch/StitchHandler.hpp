#ifndef STITCHHANDLER_HPP
#define STITCHHANDLER_HPP
#include <string>
#include <vector>
#include "hb_videostitch_interface.h"
#include "hb_mem_mgr.h"
#include "stitch_utils.h"
#include "hb_vpm_data_info.h"

class StitchHandler {
public:
    static StitchHandler& GetInstance() {
        static StitchHandler instance;
        return instance;
    }

    bool ParseCfg(std::string cfg_file, stitch_test_ctx_t &test_ctx);
    bool Stitch(const std::vector<std::pair<pym_buffer_v3_t, uint32_t>> &src_bufs, stitch_test_ctx_t &test_ctx, hb_mem_graphic_buf_t &dst_buf);

private:
    StitchHandler();
    ~StitchHandler();
    StitchHandler(const StitchHandler&) = delete;
    StitchHandler& operator=(const StitchHandler&) = delete;

    bool Init();
    void Deinit();
};

#endif // STITCHHANDLER_HPP