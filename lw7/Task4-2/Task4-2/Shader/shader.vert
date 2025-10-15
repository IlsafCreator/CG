#version 330 core
layout(location = 0) in vec3 _position;
layout(location = 1) in vec2 _textureCoord;

out vec2 textureCoord;

uniform mat4 mvp;

void main()
{
    gl_Position = mvp * vec4(_position, 1.0);
    textureCoord = _textureCoord;
}