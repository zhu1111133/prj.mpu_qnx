#include <GLES3/gl32.h>
#include "gles_debug.hpp"
#include "gles_winsys.hpp"
#include "parser_utils.hpp"
#include <hb_mem_mgr.h>
#include <CameraManager.hpp>

class TextureRender {
public:
    void update(hb_mem_graphic_buf_t &graph_buf);
    void update(FrameBufferDescriptor* graph_buf);
    TextureRender(egl_winsys* winsys, GLuint program_id, GLfloat* vertices);
    ~TextureRender();
private:

    TextureRender(const TextureRender &instance);
    const TextureRender &operator=(const TextureRender &instance);

    GLuint m_program_id;
    GLuint m_texture_id;
    GLuint m_vbo_id;
    GLuint m_vao_id; //up_left, up_right, down_left, down_right, center
    GLfloat m_vertices[20];

    EGLImage m_image;
    egl_winsys* shared_winsys;

    std::map<int32_t, GLuint> textureIdMap;
};