#include <iostream>
#include <stdexcept>
#include <stdint.h>
#include <unistd.h>
#include "MvcManager.hpp"
#include "logger.hpp"
#if defined(__QNX__)
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>
#include "ScreenWinsys.hpp"
#include "gles_shader.hpp"
#else
#endif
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

#if defined(__QNX__)

void MvcManager::displayLoop(uint32_t idu){
    if(idu >= 2){
        loge("Idu id out of range.")
        return;
    }
    while (!m_stop) {
        auto index = m_disp_que[idu].dequeue();
        if(!index.has_value()){
            continue;
        }
        dispHdlVec[idu]->update(ScreenWinsys::getInstance().m_disp_gbufs[idu][*index].virt_addr[0]);
        if(!m_render_que[idu].enqueue(*index)){
            logw("m_render_que %d enqueue failed.", idu);
        }
    }
}


void MvcManager::renderPipelines(std::vector<uint32_t>&devid, uint32_t idu, uint32_t buf_index){
    // static uint32_t counter = 0;
    const GLushort indices[] = {0, 1, 2, 0, 2, 3};
    glBindFramebuffer(GL_FRAMEBUFFER, ScreenWinsys::getInstance().m_disp_fbos[idu][buf_index].gl_fbo);

    for(uint32_t i = 0; i < devid.size(); ++i)
    {
        FrameBufferDescriptor* frameBufDes;
        std::shared_ptr<CameraDevice> cameraDevice = nullptr;
        if(CameraManager::getInstance()->getCameraDevice(cameraDeviceIdVec[devid[i]], cameraDevice) == ReturnVal::OK)
        {

            if(cameraDevice->dequeueBuffer(&frameBufDes) == ReturnVal::OK)
            {
                // render camera buffer
                camWinVec[devid[i]]->update(frameBufDes);
            }

        }
    }

    glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices, devid.size());
    glFinish();

    // counter++;
    // std::string dump_name = "dump_image_idu_" + std::to_string(idu) + "_" + std::to_string(counter) + ".raw";
    // if(dumpToFile(dump_name.c_str(), ScreenWinsys::getInstance().m_hb_gbufs[idu].virt_addr[0], 2560*1310*3/2) != 0){
    //     loge("dump failed. %s", dump_name.c_str());
    // }

    for(uint32_t i = 0; i < devid.size(); ++i)
    {
        std::shared_ptr<CameraDevice> cameraDevice = nullptr;
        if(CameraManager::getInstance()->getCameraDevice(cameraDeviceIdVec[devid[i]], cameraDevice) == ReturnVal::OK)
        {
            if(cameraDevice->enqueueBuffer() != ReturnVal::OK)
            {
                LogE << "enqueueBuffer failed.";
            }
        }
    }
}

void MvcManager::run() {
    initGles();
    for(uint32_t idu = 0; idu < 2; ++idu){
        for(uint32_t i = 0; i < ScreenWinsys::getInstance().m_dummy_swapchain_image_num_; ++i){
            if(!m_render_que[idu].enqueue(i)){
                logw("m_render_que %d enqueue failed.", idu)
            }
        }
    }
    disp0_loop = std::thread(&MvcManager::displayLoop, this, 0);
    disp1_loop = std::thread(&MvcManager::displayLoop, this, 1);
    cameraDeviceIdVec = m_option.m_options[option_parser::CAMERA_LIST].val_list;
    for(uint32_t i = 0; i < cameraDeviceIdVec.size(); ++i)
    {
        camWinVec.emplace_back(new TextureRender(m_program_11v.gl_program_id, i));

    }
    uint32_t counter = 0;
    uint32_t tx0_size = (cameraDeviceIdVec.size() >= 8 ? 8 : cameraDeviceIdVec.size());

    std::vector<uint32_t> tx0_devid_list;
    std::vector<uint32_t> tx1_devid_list;
    for(uint32_t i = 0; i < tx0_size; ++i)
    {
        tx0_devid_list.push_back(i);
    }
    for(uint32_t i = tx0_size; i < cameraDeviceIdVec.size(); ++i)
    {
        tx1_devid_list.push_back(i);
    }
    std::vector<uint32_t> default_devid_list;
    for(uint32_t i = 0; i < cameraDeviceIdVec.size(); ++i)
    {
        default_devid_list.push_back(i);
    }

    while (!m_stop) {
        if (BoardMode(m_option.m_options[option_parser::BOARD_MODE].val) == BoardMode::J6X_TX0){
            auto index = m_render_que[0].dequeue();
            if(!index.has_value()){
                continue;
            }
            renderPipelines(default_devid_list, 0, *index);
            if(!m_disp_que[0].enqueue(*index)){
                logw("m_disp_que 0 enqueue failed.")
            }
        }
        else if(BoardMode(m_option.m_options[option_parser::BOARD_MODE].val) == BoardMode::J6X_TX1){
            auto index = m_render_que[1].dequeue();
            if(!index.has_value()){
                continue;
            }
            renderPipelines(default_devid_list, 1, *index);
            if(!m_disp_que[1].enqueue(*index)){
                logw("m_disp_que 1 enqueue failed.")
            }
        }else{
            auto index0 = m_render_que[0].dequeue();
            if(!index0.has_value()){
                continue;
            }
            glBindVertexArray(m_vert_11v.vao_id);
            glUseProgram(m_program_11v.gl_program_id);
            glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture0"), 0);
            glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture1"), 1);
            glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture2"), 2);
            glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture3"), 3);
            glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture4"), 4);
            glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture5"), 5);
            glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture6"), 6);
            glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture7"), 7);
            glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture8"), 8);
            glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture9"), 9);
            glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture10"), 10);
            renderPipelines(tx0_devid_list, 0, *index0);

            auto index1 = m_render_que[1].dequeue();
            if(!index1.has_value()){
                continue;
            }
            glBindVertexArray(m_vert_4v.vao_id);
            glUseProgram(m_program_4v.gl_program_id);
            glUniform1i(glGetUniformLocation(m_program_4v.gl_program_id, "m_texture0"), 8);
            glUniform1i(glGetUniformLocation(m_program_4v.gl_program_id, "m_texture1"), 9);
            glUniform1i(glGetUniformLocation(m_program_4v.gl_program_id, "m_texture2"), 10);
            glUniform1i(glGetUniformLocation(m_program_4v.gl_program_id, "m_texture3"), 11);
            glUniform1i(glGetUniformLocation(m_program_4v.gl_program_id, "m_texture4"), 12);
            renderPipelines(tx1_devid_list, 1, *index1);

            if(!m_disp_que[0].enqueue(*index0)){
                logw("m_disp_que 0 enqueue failed.")
            }
            if(!m_disp_que[1].enqueue(*index1)){
                logw("m_disp_que 1 enqueue failed.")
            }

        }
    }
    disp0_loop.join();
    disp1_loop.join();
    ScreenWinsys::getInstance().m_egl_image_factory.releaseInternalRes();
    CameraManager::getInstance()->deInit();
    ScreenWinsys::getInstance().deInit();
}
#else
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
#endif

MvcManager::MvcManager(option_parser &app_options)
    : m_option(app_options)
#if defined(__QNX__)
#else
    , winsys(nullptr)
#endif
    {

    }

MvcManager::~MvcManager() {
    de_init();

#if defined(__QNX__)
#else
    if (winsys != nullptr) {
        winsys->de_init();
        delete winsys;
        winsys = nullptr;
    }
#endif
#ifdef CAMERA_ADAPTION_ISOK

#else
    for (auto& it : bufferHndlVec)
    {
        it.release();
    }
#endif
}

void MvcManager::init() {

    switch (BoardMode(m_option.m_options[option_parser::BOARD_MODE].val)) {
        case BoardMode::J6X_TX01: {
            // note: diaplay1 has the same size as display 0
            m_option.m_options[option_parser::WIN_WIDTH].val = m_option.m_options[option_parser::WIN_WIDTH].val * 2;
            break;
        }
        case BoardMode::J6X_TX0:
            break;
        case BoardMode::J6X_TX1:
            break;
        default:
            throw std::runtime_error("unknow BoardMode");
    }
    dispIdVec.push_back(0);
    dispIdVec.push_back(1);

#if defined(__QNX__)
#else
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
#endif
    switch (BoardType(m_option.m_options[option_parser::BOARD_TYPE].val)) {
        case BoardType::J6X_BOARD_HORIZON: {
            m_option.m_sampleBoardCfgpath = m_option.m_sampleBinpath + "/cfg/horizon";
            break;
        }
        case BoardType::J6X_BOARD_JTOUR: {
            m_option.m_sampleBoardCfgpath = m_option.m_sampleBinpath + "/cfg/jtour";
            break;
        }
        case BoardType::J6X_BOARD_ZEEKR: {
            m_option.m_sampleBoardCfgpath = m_option.m_sampleBinpath + "/cfg/zeekr";
            break;
        }
        case BoardType::J6X_BOARD_DONGFENG: {
            m_option.m_sampleBoardCfgpath = m_option.m_sampleBinpath + "/cfg/dongfeng";
            break;
        }
        default:
            m_option.m_sampleBoardCfgpath = m_option.m_sampleBinpath + "/cfg/jtour";
    }

    switch (CameraType(m_option.m_options[option_parser::CAMERA_TYPE].val)) {
        case CameraType::HORIZON: {
            m_option.m_sampleCameraCfgpath = m_option.m_sampleBoardCfgpath + "/horizon_camera";
            break;
        }
        case CameraType::JTOUR: {
            m_option.m_sampleCameraCfgpath = m_option.m_sampleBoardCfgpath + "/jtour_camera";
            break;
        }
        case CameraType::ZEEKR: {
            m_option.m_sampleCameraCfgpath = m_option.m_sampleBoardCfgpath + "/zeekr_camera";
            break;
        }
        case CameraType::DONGFENG: {
            m_option.m_sampleCameraCfgpath = m_option.m_sampleBoardCfgpath + "/dongfeng_camera";
            break;
        }
        default:
            m_option.m_sampleCameraCfgpath = m_option.m_sampleBoardCfgpath + "/jtour_camera";
    }

    initDisplay();
    initCamera();
    initWindow();
#if defined(__QNX__)
#else
    initGles();
#endif

    m_stop = false;
}

void MvcManager::de_init() {
    // stop run thread
    m_stop = true;
#if defined(__QNX__)
    m_disp_que[0].close();
    m_disp_que[1].close();
    m_render_que[0].close();
    m_render_que[1].close();
#endif
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

void MvcManager::initWindow() {
#if defined(__QNX__)
#else
    int32_t ret = 0;

    ret = winsys->init();
    if (ret != egl_winsys::INIT_SUCCESS) {
        throw std::runtime_error("winsys init failed");
    }
#endif
}

void MvcManager::initCamera() {
    LogW << "Camera config path: " << m_option.m_sampleCameraCfgpath;
    CameraManager::getInstance()->init(m_option.m_sampleCameraCfgpath);
}

#if defined(__QNX__)
void MvcManager::initGles() {
    ScreenWinsys::getInstance().init();

    m_vert_11v.data = {
        // up_left_vertices
        -1.0f, 1.0f, 0.0f, 0.0f, 1.0f, // Position 0 TexCoord 0
        -1.0f, 0.5f, 0.0f, 0.0f, 0.0f, // Position 1 TexCoord 1
        -0.5f, 0.5f, 0.0f, 1.0f, 0.0f,  // Position 2 TexCoord 2
        -0.5f, 1.0f, 0.0f, 1.0f, 1.0f,  // Position4 TexCoord 3
    };

    glClearColor(1.0f, 0.0f, 0.0f, 1.0f);

    glGenVertexArrays(1, &m_vert_11v.vao_id);
    glGenBuffers(1, &m_vert_11v.vbo_id);

    glBindVertexArray(m_vert_11v.vao_id);
    glBindBuffer(GL_ARRAY_BUFFER, m_vert_11v.vbo_id);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * m_vert_11v.data.size(),
                 m_vert_11v.data.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (void *)(0 * sizeof(GLfloat)));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (void *)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);
    m_program_11v.vert_shader_name = m_option.m_sampleBinpath + "shader/shader_11v.vert";
    m_program_11v.frag_shader_name = m_option.m_sampleBinpath + "shader/nv12_11v.frag";

    m_program_11v.gl_program_id = create_program(m_program_11v.vert_shader_name.c_str(), m_program_11v.frag_shader_name.c_str());


    glUseProgram(m_program_11v.gl_program_id);
   
    glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture0"), 0);
    glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture1"), 1);
    glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture2"), 2);
    glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture3"), 3);
    glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture4"), 4);
    glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture5"), 5);
    glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture6"), 6);
    glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture7"), 7);
    glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture8"), 8);
    glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture9"), 9);
    glUniform1i(glGetUniformLocation(m_program_11v.gl_program_id, "m_texture10"), 10);

    if(BoardMode(m_option.m_options[option_parser::BOARD_MODE].val) == BoardMode::J6X_TX01){
        m_vert_4v.data = {
            // up_left_vertices
            -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,  // Position 0 TexCoord 0
            -1.0f,  0.0f, 0.0f, 0.0f, 0.0f, // Position 1 TexCoord 1
            0.0f,  0.0f, 0.0f, 1.0f, 0.0f,  // Position 2 TexCoord 2
            0.0f,  1.0f, 0.0f, 1.0f, 1.0f,    // Position4 TexCoord 3
        };

        glClearColor(1.0f, 0.0f, 0.0f, 1.0f);

        glGenVertexArrays(1, &m_vert_4v.vao_id);
        glGenBuffers(1, &m_vert_4v.vbo_id);

        glBindVertexArray(m_vert_4v.vao_id);
        glBindBuffer(GL_ARRAY_BUFFER, m_vert_4v.vbo_id);
        glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * m_vert_4v.data.size(),
                m_vert_4v.data.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (void *)(0 * sizeof(GLfloat)));
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (void *)(3 * sizeof(GLfloat)));
        glEnableVertexAttribArray(1);

        m_program_4v.vert_shader_name = m_option.m_sampleBinpath + "shader/shader_4v.vert";
        m_program_4v.frag_shader_name = m_option.m_sampleBinpath + "shader/nv12_4v.frag";

        m_program_4v.gl_program_id = create_program(m_program_4v.vert_shader_name.c_str(), m_program_4v.frag_shader_name.c_str());
    }
}
#else
void MvcManager::initGles() {
    if (BoardMode(m_option.m_options[option_parser::BOARD_MODE].val) == BoardMode::J6X_TX0
    || BoardMode(m_option.m_options[option_parser::BOARD_MODE].val) == BoardMode::J6X_TX1)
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
    else if(BoardMode(m_option.m_options[option_parser::BOARD_MODE].val) == BoardMode::J6X_TX01)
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
        if (BoardMode(m_option.m_options[option_parser::BOARD_MODE].val) == BoardMode::J6X_TX01) {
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
#endif

void MvcManager::initDisplay()
{
#if defined(__QNX__)
    LogW << "Idu config path: " << m_option.m_sampleBoardCfgpath;
    for(auto dispId : dispIdVec) {
        dispHdlVec.emplace_back(std::make_unique<DisplayHandler>(dispId, m_option.m_sampleBoardCfgpath));
    }
#endif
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

std::vector<uint8_t> MvcManager::GetSerDesPinstatus()
{
    std::vector<uint8_t> serdesPinStatus;
#if defined(__QNX__)
    serdesPinStatus.resize(19);
    std::fill(serdesPinStatus.begin(), serdesPinStatus.end(), 0x00);
    int32_t ret = hbn_des_get_pin_state(serdesPinStatus.data());
    if(ret != 0)
    {
        LogE << "hbn_des_get_pin_state failed.";
    }
#endif
    return serdesPinStatus;
}

std::vector<bool> MvcManager::GetFrameLostInfo()
{
    return CameraManager::getInstance()->getFrameLostErrInfo();
}

std::vector<bool> MvcManager::GetFrameRateInfo()
{
    return CameraManager::getInstance()->getFrameRateErrInfo();
}