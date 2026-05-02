#version 330 core

layout(location = 0) in vec2 position;

uniform vec2 resolution;

void main() {
    vec2 pos = vec2(position.x, resolution.y - position.y - 1.0);
    pos = position / resolution * 2.0 - 1.0;

    gl_Position = vec4(pos, 0.0, 1.0);
}
