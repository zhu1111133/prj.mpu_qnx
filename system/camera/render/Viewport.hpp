#include <GLES3/gl32.h>

/*
                        ^ (1.0)
        |            Disp 0            |
        --------------------------------
        |   1   |   2   |   9   |  10  |
        ----------------|---------------
        |   3   |   4   |   11  |      |
(-1.0)---------------------------------------> (1.0)
        |   5   |   6   |       |      |
        --------|-------|---------------
        |   7   |   8   |       |      |
        --------------------------------
                        |
                     (-1.0)

*/
    GLfloat jetour_vertices_1_1[] = {
        -1.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
        -1.0f, 0.5f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
        -0.5f, 0.5f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
        -0.5f, 1.0f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
    };
    GLfloat jetour_vertices_1_2[] = {
        -0.5f, 1.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
        -0.5f, 0.5f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
        0.0f, 0.5f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
        0.0f, 1.0f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
    };
    GLfloat jetour_vertices_1_3[] = {
        0.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
        0.0f, 0.5f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
        0.5f, 0.5f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
        0.5f, 1.0f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
    };
    GLfloat jetour_vertices_1_4[] = {
        0.5f, 1.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
        0.5f, 0.5f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
        1.0f, 0.5f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
        1.0f, 1.0f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
    };
    GLfloat jetour_vertices_2_1[] = {
        -1.0f, 0.5f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
        -1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
        -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
        -0.5f, 0.5f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
    };
    GLfloat jetour_vertices_2_2[] = {
        -0.5f, 0.5f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
        -0.5f, 0.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
        0.0f, 0.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
        0.0f, 0.5f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
    };
    GLfloat jetour_vertices_2_3[] = {
        0.0f, 0.5f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
        0.0f, 0.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
        0.5f, 0.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
        0.5f, 0.5f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
    };
    GLfloat jetour_vertices_3_1[] = {
        -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
        -1.0f, -0.5f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
        -0.5f, -0.5f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
        -0.5f, 0.0f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
    };
    GLfloat jetour_vertices_3_2[] = {
        -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
        -0.5f, -0.5f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
        0.0f, -0.5f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
    };
    GLfloat jetour_vertices_4_1[] = {
        -1.0f, -0.5f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
        -1.0f, -1.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
        -0.5f, -1.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
        -0.5f, -0.5f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
    };
    GLfloat jetour_vertices_4_2[] = {
        -0.5f, -0.5f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
        -0.5f, -1.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
        0.0f, -1.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
        0.0f, -0.5f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
    };



    /*
                        ^ (1.0)
        |     Disp 0    |    Disp 1    |
        --------------------------------
        | 1 | 2 |       |   9   |  10  |
        --------|       |---------------
        | 3 | 4 |       |   11  |      |
(-1.0)---------------------------------------> (1.0)
        | 5 | 6 |       |       |      |
        --------|       |---------------
        | 7 | 8 |       |       |      |
        --------------------------------
                        |
                     (-1.0)

*/

        GLfloat platform_vertices_1_1[] = {
            -1.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
            -1.0f, 0.5f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
            -0.75f, 0.5f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
            -0.75f, 1.0f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
        };
        GLfloat platform_vertices_1_2[] = {
            -0.75f, 1.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
            -0.75f, 0.5f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
            -0.5f, 0.5f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
            -0.5f, 1.0f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
        };
        GLfloat platform_vertices_2_1[] = {
            -1.0f, 0.5f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
            -1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
            -0.75f, 0.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
            -0.75f, 0.5f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
        };
        GLfloat platform_vertices_2_2[] = {
            -0.75f, 0.5f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
            -0.75f, 0.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
            -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
            -0.5f, 0.5f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
        };
        GLfloat platform_vertices_3_1[] = {
            -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
            -1.0f, -0.5f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
            -0.75f, -0.5f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
            -0.75f, 0.0f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
        };
        GLfloat platform_vertices_3_2[] = {
            -0.75f, 0.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
            -0.75f, -0.5f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
            -0.5f, -0.5f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
            -0.5f, 0.0f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
        };
        GLfloat platform_vertices_4_1[] = {
            -1.0f, -0.5f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
            -1.0f, -1.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
            -0.75f, -1.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
            -0.75f, -0.5f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
        };
        GLfloat platform_vertices_4_2[] = {
            -0.75f, -0.5f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
            -0.75f, -1.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
            -0.5f, -1.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
            -0.5f, -0.5f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
        };

        GLfloat platform_vertices_sec_1_1[] = {
            0.0f, 1.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
            0.0f, 0.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
            0.5f, 0.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
            0.5f, 1.0f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
        };
        GLfloat platform_vertices_sec_1_2[] = {
            0.5f, 1.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
            0.5f, 0.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
            1.0f, 0.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
            1.0f, 1.0f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
        };
        GLfloat platform_vertices_sec_1_3[] = {
            0.0f, 0.0f, 0.0f, 1.0f, 0.0f,  // Position 0 TexCoord 0
            0.0f, -1.0f, 0.0f, 1.0f, 1.0f, // Position 1 TexCoord 1
            0.5f, -1.0f, 0.0f, 0.0f, 1.0f,  // Position 2 TexCoord 2
            0.5f, 0.0f, 0.0f, 0.0f, 0.0f,    // Position4 TexCoord 3
        };