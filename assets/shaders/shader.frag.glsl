#version 330 core

out vec4 FragColor;

uniform float ts; // time in seconds since last frame
uniform float time; // time in seconds since program start
uniform vec2 resolution; // window resolution
uniform vec2 mouse; // current mouse location relative to bottom-left of window

const vec4 BG_COLOR = vec4(0.0, 0.0, 0.0, 1.0);
const float PI = 3.1415926;

struct Circle {
    vec2 center;
    float radius;
};

void draw_circle(Circle c, vec4 color) {
    if (distance(gl_FragCoord.xy, c.center) <= c.radius) {
        FragColor = color;
    }
}

void main() {
    FragColor = BG_COLOR;

    Circle c;
    c.center = mouse;
    c.radius = 100.0;

    float angle_speed = 1.0;
    Circle c2;
    c2.center = c.center + c.radius * vec2(cos(angle_speed * 2 * PI * time), sin(angle_speed * 2 * PI * time));
    c2.radius = 10.0;

    draw_circle(c, vec4(.0, .0, 1.0, 1.0));
    draw_circle(c2, vec4(1.0));
}
