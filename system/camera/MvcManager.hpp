#ifndef MVC_MANAGER
#define MVC_MANAGER
#include <mutex>
#include <vector>
#include "parser_utils.hpp"
#if defined(__QNX__)
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>
#include <thread>
#include "safe_queue.hpp"
#else
#include "gles_winsys.hpp"
#include "FontRender.hpp"
#endif
#include "gles_debug.hpp"
#include "gles_shader.hpp"
#include "TextureRender.hpp"
#include "buffer_utils.hpp"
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
    std::vector<uint8_t> GetSerDesPinstatus();
    std::vector<bool> GetFrameLostInfo();
    std::vector<bool> GetFrameRateInfo();

    struct Vertex
    {
        std::vector<GLfloat> data;
        GLuint vbo_id;
        GLuint vao_id;
    };

    struct GLSLProgram
    {
        std::string vert_shader_name;
        std::string frag_shader_name;
        GLuint gl_program_id;
    };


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
#if defined(__QNX__)
    Vertex m_vert_11v;
    GLSLProgram m_program_11v;
    Vertex m_vert_4v;
    GLSLProgram m_program_4v;
    std::thread disp0_loop;
    std::thread disp1_loop;
    ThreadSafeQueue<uint32_t> m_disp_que[2];
    ThreadSafeQueue<uint32_t> m_render_que[2];
    void renderPipelines(std::vector<uint32_t>&pipelines, uint32_t idu, uint32_t buf_index);
    void displayLoop(uint32_t idu);
#else
#ifdef MULTI_WINDOW
    egl_winsys* winSysPri;
    egl_winsys* winSysSec;
#else
    egl_winsys* winsys;
#endif
    // Shader info
    std::shared_ptr<Shader> mTextureShader = nullptr;
    std::shared_ptr<Shader> mTextShader = nullptr;
    Shader *multiThreadStitchProgram;
#endif

    // GLES context resouurces
    std::vector<GLfloat*> vertices_vec_4;
    std::vector<GLfloat*> vertices_vec_11;
    std::vector<std::tuple<GLfloat, GLfloat, GLfloat>> text_pos_scale_vec;
    // camera info
    std::vector<TextureRender*> camWinVec;

    std::vector<BufferAlloc> bufferHndlVec;
    std::vector<uint32_t> cameraDeviceIdVec;
    // display info
    std::vector<uint32_t> dispIdVec;
    std::vector<std::unique_ptr<DisplayHandler>> dispHdlVec;
};
#endif