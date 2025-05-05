#include <GLES3/gl32.h>
#include "gles_debug.hpp"
#include "gles_winsys.hpp"
#include "gles_shader.hpp"
#include "singleton.hpp"
#include <map>
#include <ft2build.h>
#include FT_FREETYPE_H

struct vec3 {
    float x;
    float y;
    float z;
};

struct Character {
    GLuint TextureID;   // ID handle of the glyph texture
    glm::ivec2 Size;    // Size of glyph
    glm::ivec2 Bearing;  // Offset from baseline to left/top of glyph
    GLuint Advance;    // Horizontal offset to advance to next glyph
};

class FontRender : public Singleton<FontRender> {
public:
    void init(GLuint program_id, egl_winsys* winsys, const std::string& fontPath);
    void initFreeType(const std::string& fontPath);
    void renderText(std::string text, GLfloat x, GLfloat y, GLfloat scale = 2.0f, vec3 color = {1.0f, 1.0f, 1.0f});

private:
    std::map<GLchar, Character> Characters;
    GLuint m_program_id;
    GLuint m_vbo_id;
    GLuint m_vao_id;
    GLfloat m_vertices[20];

    egl_winsys* shared_winsys;

};