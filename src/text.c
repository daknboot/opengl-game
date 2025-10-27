#include <stdio.h>
#include <stdlib.h>
#include <glad/gl.h>
#include <cglm/cglm.h>
#include "text.h"

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-braces"
#pragma GCC diagnostic ignored "-Wunused-function"
#endif

#define STB_EASY_FONT_IMPLEMENTATION
#include "stb_easy_font.h"

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

static const char* VS_SRC =
"#version 460 core\n"
"layout(location=0) in vec2 aPos;\n"
"uniform mat4 uProj;\n"
"uniform float uScreenH;\n"
"uniform float uScale;\n"
"void main(){\n"
"   float sx = aPos.x * uScale;\n"
"   float sy = aPos.y * uScale;\n"
"   vec2 p = vec2(sx, uScreenH - sy);\n"
"   gl_Position = uProj * vec4(p, 0.0, 1.0);\n"
"}\n";

static const char* FS_SRC =
"#version 460 core\n"
"uniform vec4 uColor;\n"
"out vec4 FragColor;\n"
"void main(){ FragColor = uColor; }\n";

static GLuint s_prog=0, s_vao=0, s_vbo=0;

static GLuint compile(GLenum type, const char* src){
    GLuint sh=glCreateShader(type);
    glShaderSource(sh,1,&src,NULL);
    glCompileShader(sh);
    GLint ok=0; glGetShaderiv(sh,GL_COMPILE_STATUS,&ok);
    if(!ok){ char log[1024]; glGetShaderInfoLog(sh,1024,NULL,log);
        fprintf(stderr,"text shader compile error:\n%s\n",log); glDeleteShader(sh); return 0; }
    return sh;
}

int text_init(void){
    GLuint vs=compile(GL_VERTEX_SHADER,VS_SRC); if(!vs) return 0;
    GLuint fs=compile(GL_FRAGMENT_SHADER,FS_SRC); if(!fs){ glDeleteShader(vs); return 0; }
    s_prog=glCreateProgram(); glAttachShader(s_prog,vs); glAttachShader(s_prog,fs); glLinkProgram(s_prog);
    glDeleteShader(vs); glDeleteShader(fs);
    GLint ok=0; glGetProgramiv(s_prog,GL_LINK_STATUS,&ok);
    if(!ok){ char log[1024]; glGetProgramInfoLog(s_prog,1024,NULL,log);
        fprintf(stderr,"text link error:\n%s\n",log); glDeleteProgram(s_prog); s_prog=0; return 0; }

    glGenVertexArrays(1,&s_vao);
    glGenBuffers(1,&s_vbo);
    glBindVertexArray(s_vao);
    glBindBuffer(GL_ARRAY_BUFFER,s_vbo);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    return 1;
}

void text_draw(const float *proj, float x, float y_top, float screen_h, const char* s, const float color[4])
{
    if(!s_prog || !s || !*s) return;

    static unsigned char raw[64*1024];
    int quads = stb_easy_font_print(x, y_top, (char*)s, NULL, raw, sizeof(raw));
    if(quads <= 0) return;

    const int triVertsPerQuad = 6;
    int triVerts = quads * triVertsPerQuad;

    float* tri = (float*)malloc((size_t)triVerts * 2 * sizeof(float));
    if(!tri) return;

    for(int q=0; q<quads; ++q){
        unsigned char* base = raw + q * 4 * 16;
        float* v0 = (float*)(base +  0);
        float* v1 = (float*)(base + 16);
        float* v2 = (float*)(base + 32);
        float* v3 = (float*)(base + 48);
        int o = q * triVertsPerQuad * 2;
        tri[o+0]=v0[0]; tri[o+1]=v0[1];
        tri[o+2]=v1[0]; tri[o+3]=v1[1];
        tri[o+4]=v2[0]; tri[o+5]=v2[1];
        tri[o+6]=v0[0]; tri[o+7]=v0[1];
        tri[o+8]=v2[0]; tri[o+9]=v2[1];
        tri[o+10]=v3[0]; tri[o+11]=v3[1];
    }

    glUseProgram(s_prog);

    GLint locProj  = glGetUniformLocation(s_prog, "uProj");
    GLint locColor = glGetUniformLocation(s_prog, "uColor");
    GLint locH     = glGetUniformLocation(s_prog, "uScreenH");
    GLint locScale = glGetUniformLocation(s_prog, "uScale");

    glUniformMatrix4fv(locProj, 1, GL_FALSE, proj);
    glUniform4fv(locColor, 1, color ? color : (float[4]){1,1,1,1});
    glUniform1f(locH, screen_h);
    glUniform1f(locScale, 2.0f);   // e.g. 1.2–2.0 for larger text

    if(color) glUniform4fv(locColor, 1, color); else glUniform4f(locColor,1,1,1,1);

    glBindVertexArray(s_vao);
    glBindBuffer(GL_ARRAY_BUFFER,s_vbo);
    glBufferData(GL_ARRAY_BUFFER,(GLsizeiptr)(triVerts*2*sizeof(float)),tri,GL_DYNAMIC_DRAW);
    glDrawArrays(GL_TRIANGLES,0,triVerts);
    glBindVertexArray(0);

    free(tri);
}
