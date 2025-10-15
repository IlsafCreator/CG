#version 330 core
layout(location = 0) in vec3 _Position;
layout(location = 1) in vec3 _Normal;
layout(location = 2) in vec3 _Color;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 FragPos;
out vec3 Normal;
out vec3 Color;

void main()
{
    FragPos = vec3(model * vec4(_Position, 1.0));
    Normal = mat3(transpose(inverse(model))) * _Normal;
    Color = _Color;
    gl_Position = projection * view * model * vec4(_Position, 1.0);
}
