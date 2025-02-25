#ifndef MVC_MANAGER
#define MVC_MANAGER
#include <mutex>
#include <vector>
#include "parser_utils.hpp"
#include "gles_winsys.hpp"
#include "gles_debug.hpp"
#include "gles_shader.hpp"
#include "buffer_utils.hpp"
#include "TextureRender.hpp"
#include "FontRender.hpp"
#include "DisplayHandler.hpp"
#include "CameraManager.hpp"


class MvcManager {
public:
    static MvcManager *getInstance(option_parser &app_options);
    static void deletInstance(void);
    void run();

    // App info
    option_parser &m_option;

    int32_t DumpCameraYuv(const uint32_t& camera_id, std::string& dumpedFile);

private:

    MvcManager(option_parser &app_options);
    ~MvcManager();
    MvcManager(const MvcManager& instance);
    const MvcManager &operator=(const MvcManager &instance);
    void init(void);
    void de_init(void);

    void initWindow();
    void initGles();
    void initCamera();
    void initDisplay();

    // Singleton ptr
    static MvcManager *m_singleInstance;
    static std::mutex m_mutex;
    bool m_stop = false;
    // Window sys info
#ifdef MULTI_WINDOW
    egl_winsys* winSysPri;
    egl_winsys* winSysSec;
#else
    egl_winsys* winsys;
#endif
    // Shader info
    std::shared_ptr<Shader> mTextureShader = nullptr;
    std::shared_ptr<Shader> mTextShader = nullptr;
    // GLES context resouurces
    Shader *multiThreadStitchProgram;
    std::vector<GLfloat*> vertices_vec_4;
    std::vector<GLfloat*> vertices_vec_11;
    std::vector<std::tuple<GLfloat, GLfloat, GLfloat>> text_pos_scale_vec;
    // camera info
    std::vector<TextureRender*> camWinVec;
    std::vector<BufferAlloc> bufferHndlVec;
    std::vector<uint32_t> cameraDeviceIdVec;
    // display info
    std::unique_ptr<DisplayHandler> dispHdl;
};
#endif