#pragma once

#include "glm/glm.hpp"

struct Quad {
    glm::vec2 top_left;
    glm::vec2 extent;
};

class Renderer {
public:
    Renderer(std::uint32_t width, std::uint32_t height);

    void draw_quad(const Quad quad, glm::vec3 color);
private:
    std::uint32_t _width;
    std::uint32_t _height;
};
