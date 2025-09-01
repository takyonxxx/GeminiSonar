#ifndef SHADERS_H
#define SHADERS_H

#include <QtGui/QOpenGLContext>


namespace shaders {

// vertex shader for OpenGL GLSL
const char sonar_vert [] =
"#version 110\n"
"attribute vec2 position;\n"
"attribute vec2 texCoord;\n"
"uniform mat4 matrix;\n"
"varying vec2 textureCoord;\n"
"void main()\n"
"{\n"
"    gl_Position = matrix * vec4(position, 0.0, 1.0);\n"
"    textureCoord = texCoord;\n"
"}\n"
;

// fragment shader for OpenGL GLSL
const char sonar_frag [] =
"#version 110\n"
"varying vec2 textureCoord;         // sonar texture coordinate\n"
"uniform sampler2D sonarTexture;     // sonar image\n"
"uniform sampler2D paletteTexture;   // 256 x 1 pixels\n"
"void main()\n"
"{\n"
"    // get palette index from sonarTexture (intensity)\n"
"    vec4 index = texture2D(sonarTexture, textureCoord);\n"
"    // get colour from palette\n"
"    gl_FragColor = vec4(texture2D(paletteTexture, index.xy).rgb, 1.0);\n"
"}\n"
;

// vertex shader for OpenGL ES
const char sonar_es_vert [] =
"#version 100 es\n"
"attribute vec2 position;\n"
"attribute vec2 texCoord;\n"
"uniform mat4 matrix;\n"
"varying vec2 textureCoord;\n"
"void main()\n"
"{\n"
"    gl_Position = matrix * vec4(position, 0.0, 1.0);\n"
"    textureCoord = texCoord;\n"
"}\n"
;

// fragment shader for OpenGL ES
const char sonar_es_frag [] =
"#version 100 es\n"
"precision mediump float;\n"
"varying vec2 textureCoord;         // sonar texture coordinate\n"
"uniform sampler2D sonarTexture;     // sonar image\n"
"uniform sampler2D paletteTexture;   // 256 x 1 pixels\n"
"void main()\n"
"{\n"
"    // get palette index from sonarTexture (intensity)\n"
"    vec4 index = texture2D(sonarTexture, textureCoord);\n"
"    // get colour from palette\n"
"    gl_FragColor = vec4(texture2D(paletteTexture, index.xy).rgb, 1.0);\n"
"}\n"
;


// vertex shader for OpenGL GLSL
const char text_vert[] =
"#version 110\n"
"attribute vec2 position;\n"
"attribute vec2 texCoord;\n"
"uniform mat4 matrix;\n"
"varying vec2 textureCoord;\n"
"void main()\n"
"{\n"
"    gl_Position = matrix * vec4(position, 0.0, 1.0);\n"
"    textureCoord = texCoord;\n"
"}\n"
;

// fragment shader for OpenGL GLSL
const char text_frag[] =
"#version 110\n"
"varying vec2 textureCoord;\n"
"uniform sampler2D texture;\n"
"void main()\n"
"{\n"
"    gl_FragColor = texture2D(texture, textureCoord);\n"
"}\n"
;

// vertex shader for OpenGL ES
const char text_es_vert[] =
"#version 100 es\n"
"attribute vec2 position;\n"
"attribute vec2 texCoord;\n"
"uniform mat4 matrix;\n"
"varying vec2 textureCoord;\n"
"void main()\n"
"{\n"
"    gl_Position = matrix * vec4(position, 0.0, 1.0);\n"
"    textureCoord = texCoord;\n"
"}\n"
;

// fragment shader for OpenGL ES
const char text_es_frag[] =
"#version 100 es\n"
"precision mediump float;\n"
"varying vec2 textureCoord;\n"
"uniform sampler2D texture;\n"
"void main()\n"
"{\n"
"    gl_FragColor = texture2D(texture, textureCoord);\n"
"}\n"
;


// standard default vertex shader for OpenGL GLSL
const char default_vert[] =
"#version 110\n"
"attribute vec3 position;\n"
"uniform mat4 matrix;\n"
"void main()\n"
"{\n"
"    gl_Position = matrix * vec4(position, 1.0);\n"
"}\n"
;

// standard default fragment shader for OpenGL GLSL
const char default_frag[] =
"#version 110\n"
"uniform vec4 color;\n"
"void main()\n"
"{\n"
"    gl_FragColor = color;\n"
"}\n"
;

// standard default vertex shader for OpenGL ES
const char default_es_vert[] =
"#version 100 es\n"
"attribute vec3 position;\n"
"uniform mat4 matrix;\n"
"void main()\n"
"{\n"
"    gl_Position = matrix * vec4(position, 1.0);\n"
"}\n"
;

// standard default fragment shader for OpenGL ES
const char default_es_frag[] =
"#version 100 es\n"
"precision mediump float;\n"
"uniform vec4 color;\n"
"void main()\n"
"{\n"
"    gl_FragColor = color;\n"
"}\n"
;

}   // namespace shaders


#endif // SHADERS_H
