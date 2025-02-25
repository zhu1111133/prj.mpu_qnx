#include <iostream>
#include <stdexcept>
#include <stdint.h>
#include <unistd.h>
#include "MvcManager.hpp"
#include "logger.hpp"
#include "Viewport.hpp"

#define CAMERA_ADAPTION_ISOK

MvcManager *MvcManager::m_singleInstance = nullptr;
std::mutex MvcManager::m_mutex;

MvcManager *MvcManager::getInstance(option_parser &app_options) {
    if (m_singleInstance == nullptr) {
        std::unique_lock<std::mutex> lock(m_mutex);
        if (m_singleInstance == nullptr) {
            m_singleInstance = new MvcManager(app_options);
            m_singleInstance->init();
        }
    }

    return m_singleInstance;
}

void MvcManager::deletInstance() {
    std::unique_lock<std::mutex> lock(m_mutex);
    if (m_singleInstance) {
        delete m_singleInstance;
        m_singleInstance = nullptr;
    } else {
        LogE << "[WARN]: No instance!";
    }
}

void MvcManager::run() {
    while (!m_stop) {
#ifdef MULTI_WINDOW
    winSysPri->make_draw_current();
    winSysSec->make_draw_current();
#else
    winsys->make_draw_current();
#endif
    try {
#ifdef CAMERA_ADAPTION_ISOK
        for(uint32_t i = 0; i < cameraDeviceIdVec.size(); ++i)
        {
            FrameBufferDescriptor* frameBufDes;
            std::shared_ptr<CameraDevice> cameraDevice = nullptr;
            if(CameraManager::getInstance()->getCameraDevice(cameraDeviceIdVec[i], cameraDevice) == ReturnVal::OK)
            {

                if(cameraDevice->dequeueBuffer(&frameBufDes) == ReturnVal::OK)
                {
                    // render camera buffer
                    camWinVec[i]->update(frameBufDes);
                    // render text of camera ID
                    FontRender::getInstance()->renderText(std::to_string(cameraDeviceIdVec[i]), std::get<0>(text_pos_scale_vec[i]), std::get<1>(text_pos_scale_vec[i]), std::get<2>(text_pos_scale_vec[i]));
                }

            }
        }
#else
        for(uint32_t i = 0; i < bufferHndlVec.size(); ++i) // TODO, static image -> camera stream
        {
            camWinVec[i]->update(bufferHndlVec[i].get_buffer());
        }
#endif
        // m_option.wait();
        // LogW << "swap once begin";
        winsys->swap();

        if (m_option.m_options[option_parser::DUMP_IMAGE].val) {
            sleep(1);
            winsys->dump_one_image();
        } else {
            // void* buf = dispHdl->getBuffer();
            // uint32_t size;
            // if(egl_winsys::DUMP_SUCCESS == winsys->get_frame(buf, size))
            // {
            //     dispHdl->update(buf, size);
            // }
            // LogW << "Flip once begin";
            if (winsys->flip() != egl_gbm_drm_init::RUN_SUCCESS) {
                LogE << "flip failed, exiting...";
                exit(EXIT_FAILURE);
            }

            for(uint32_t i = 0; i < cameraDeviceIdVec.size(); ++i)
            {
                std::shared_ptr<CameraDevice> cameraDevice = nullptr;
                if(CameraManager::getInstance()->getCameraDevice(cameraDeviceIdVec[i], cameraDevice) == ReturnVal::OK)
                {
                    if(cameraDevice->enqueueBuffer() != ReturnVal::OK)
                    {
                        LogE << "enqueueBuffer failed.";
                    }
                }
            }
            // LogW << "Flip once end";
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    }
}

MvcManager::MvcManager(option_parser &app_options)
    : m_option(app_options)
    , winsys(nullptr)
    {

    }

MvcManager::~MvcManager() {
    de_init();

    if (winsys != nullptr) {
        winsys->de_init();
        delete winsys;
        winsys = nullptr;
    }
#ifdef CAMERA_ADAPTION_ISOK

#else
    for (auto& it : bufferHndlVec)
    {
        it.release();
    }
#endif
}

void MvcManager::init() {

    switch (BoardType(m_option.m_options[option_parser::BOARD_TYPE].val)) {
        case BoardType::J6E_TX01: {
            // note: diaplay1 has the same size as display 0
            m_option.m_options[option_parser::WIN_WIDTH].val = m_option.m_options[option_parser::WIN_WIDTH].val * 2;
            break;
        }
        case BoardType::J6E_TX0:
        case BoardType::J6E_TX1:
            break;
        default:
            throw std::runtime_error("unknow BoardType");
    }

    switch (winSysType(m_option.m_options[option_parser::WINSYS_TYPE].val)) {
        case winSysType::GBM: {
            winsys = new egl_gbm_drm_init(m_option.m_options[option_parser::WIN_WIDTH].val,
                          m_option.m_options[option_parser::WIN_HEIGHT].val);
            break;
        }
        case winSysType::WAYLAND: {
            winsys = new egl_wayland_init(m_option.m_options[option_parser::WIN_WIDTH].val,
                              m_option.m_options[option_parser::WIN_HEIGHT].val);
            break;
        }
        default:
            throw std::runtime_error("unknow winsys type");
    }

    switch (CameraType(m_option.m_options[option_parser::CAMERA_TYPE].val)) {
        case CameraType::HORIZON: {
            m_option.m_sampleCfgpath = m_option.m_sampleBinpath + "/cfg/horizon";
            break;
        }
        case CameraType::JTOUR: {
            m_option.m_sampleCfgpath = m_option.m_sampleBinpath + "/cfg/jtour";
            break;
        }
        default:
            m_option.m_sampleCfgpath = m_option.m_sampleBinpath + "/cfg/jtour";
    }

    // initDisplay(); // ABANDON: hb display could not init the same time with gpu drm device
    initCamera();
    initWindow();
    initGles();

    m_stop = false;
}

void MvcManager::de_init() {
    // stop run thread
    m_stop = true;
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

void MvcManager::initWindow() {
    int32_t ret = 0;

    ret = winsys->init();
    if (ret != egl_winsys::INIT_SUCCESS) {
        throw std::runtime_error("winsys init failed");
    }
}

void MvcManager::initCamera() {
    CameraManager::getInstance()->init(m_option.m_sampleCfgpath);
}

void MvcManager::initGles() {

    if (BoardType(m_option.m_options[option_parser::BOARD_TYPE].val) == BoardType::J6E_TX0
    || BoardType(m_option.m_options[option_parser::BOARD_TYPE].val) == BoardType::J6E_TX1)
    {
        vertices_vec_11.push_back(jetour_vertices_4_2);     // pipe10
        vertices_vec_11.push_back(jetour_vertices_4_1);     // pipe9
        vertices_vec_11.push_back(jetour_vertices_3_2);     // pipe8
        vertices_vec_11.push_back(jetour_vertices_3_1);     // pipe7
        vertices_vec_11.push_back(jetour_vertices_2_2);     // pipe6
        vertices_vec_11.push_back(jetour_vertices_2_1);     // pipe5
        vertices_vec_11.push_back(jetour_vertices_1_2);     // pipe4
        vertices_vec_11.push_back(jetour_vertices_1_1);     // pipe3
        vertices_vec_11.push_back(jetour_vertices_2_3);     // pipe2
        vertices_vec_11.push_back(jetour_vertices_1_4);     // pipe1
        vertices_vec_11.push_back(jetour_vertices_1_3);     // pipe0
    }
    else if(BoardType(m_option.m_options[option_parser::BOARD_TYPE].val) == BoardType::J6E_TX01)
    {
        vertices_vec_11.push_back(platform_vertices_4_2);       // pipe10
        vertices_vec_11.push_back(platform_vertices_4_1);       // pipe9
        vertices_vec_11.push_back(platform_vertices_3_2);       // pipe8
        vertices_vec_11.push_back(platform_vertices_3_1);       // pipe7
        vertices_vec_11.push_back(platform_vertices_2_2);       // pipe6
        vertices_vec_11.push_back(platform_vertices_2_1);       // pipe5
        vertices_vec_11.push_back(platform_vertices_1_2);       // pipe4
        vertices_vec_11.push_back(platform_vertices_1_1);       // pipe3
        vertices_vec_11.push_back(platform_vertices_sec_1_3);   // pipe2
        vertices_vec_11.push_back(platform_vertices_sec_1_2);   // pipe1
        vertices_vec_11.push_back(platform_vertices_sec_1_1);   // pipe0
    }

    for(auto& vertice : vertices_vec_11)
    {
        float scale = 1.0f;
        if (BoardType(m_option.m_options[option_parser::BOARD_TYPE].val) == BoardType::J6E_TX01) {
            scale = vertice[0] >= 0.0f ? 2.0f : 1.0f;
        }
        text_pos_scale_vec.emplace_back(std::make_tuple((vertice[0]+1.0f)*0.5*winsys->win_w, (vertice[1]+1.0f)*0.5*winsys->win_h, scale));
    }

    winsys->make_draw_current();
    // clear viewport
    glViewport(0, 0,
           m_option.m_options[option_parser::WIN_WIDTH].val,
           m_option.m_options[option_parser::WIN_HEIGHT].val);

    glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    if (m_option.m_options[option_parser::DEBUG_CTX].val) {
        int32_t ret = winsys->set_gles_debug_output_context();
        if (ret != egl_winsys::INIT_SUCCESS) {
            throw std::runtime_error("set debug context failed");
        }
    }
    std::string textureVsPath = m_option.m_sampleBinpath + "shader/texture.vs";
    std::string textureFsPath = m_option.m_sampleBinpath + "shader/texture.fs";
    std::string textVsPath = m_option.m_sampleBinpath + "shader/text.vs";
    std::string textFsPath = m_option.m_sampleBinpath + "shader/text.fs";
    mTextureShader = std::shared_ptr<Shader>(new Shader(textureVsPath.c_str(), textureFsPath.c_str()));
    mTextShader = std::shared_ptr<Shader>(new Shader(textVsPath.c_str(), textFsPath.c_str()));

    if (mTextureShader->program_id == 0 || mTextShader->program_id == 0) {
    // if (mTextureShader->program_id == 0) {
        throw std::runtime_error("gles create program failed");
    }
#ifdef CAMERA_ADAPTION_ISOK
    cameraDeviceIdVec = m_option.m_options[option_parser::CAMERA_LIST].val_list; //TODO
    for(uint32_t i = 0; i < cameraDeviceIdVec.size(); ++i)
#else
    for(uint32_t i = 0; i < bufferHndlVec.size(); ++i)
#endif
    {
        camWinVec.emplace_back(new TextureRender(winsys,
                        mTextureShader->program_id,
                        vertices_vec_11[i]));
    }
    FontRender::getInstance()->init(mTextShader->program_id, winsys, m_option.m_sampleBinpath + "/fonts/arial.ttf");
    // must unbind the context, cause context could not share in two threads
    eglMakeCurrent(winsys->egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
}

void MvcManager::initDisplay()
{
    dispHdl = std::unique_ptr<DisplayHandler>(new DisplayHandler(0, m_option.m_sampleCfgpath));
}

int32_t MvcManager::DumpCameraYuv(const uint32_t& camera_id, std::string& dumpedFile)
{
    std::shared_ptr<CameraDevice> cameraDevice = nullptr;
    if(CameraManager::getInstance()->getCameraDevice(camera_id, cameraDevice) == ReturnVal::OK)
    {
        if((int32_t)cameraDevice->dumpBuffer(dumpedFile) == 0)
        {
            return 0;
        }
    }

    return -1;
}