#include "renderer.hpp"
#include "shader_program.hpp"

#define GLEW_NO_GLU
#include "GL/glew.h"

Renderer::Renderer(std::uint32_t width, std::uint32_t height) : _width(width), _height(height) {}

void Renderer::draw_quad(const Quad quad, glm::vec3 color) {
    glm::vec2 vertices[] = {
        glm::vec2 { quad.top_left.x + quad.extent.x, quad.top_left.y },
        quad.top_left,
        glm::vec2 { quad.top_left.x, quad.top_left.y + quad.extent.y },
        quad.top_left + quad.extent
    };
    std::uint32_t indices[] = { 0, 1, 2, 2, 3, 0 };

    GLuint va;
    glCreateVertexArrays(1, &va);
    glBindVertexArray(va);

    GLuint vb;
    glGenBuffers(1, &vb);
    glBindBuffer(GL_ARRAY_BUFFER, vb);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, false, 2 * sizeof(float), 0);

    GLuint ib;
    glGenBuffers(1, &ib);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ib);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    auto vs_source = read_shader("assets/shaders/quad.vert.glsl");
    auto fs_source = read_shader("assets/shaders/quad.frag.glsl");
    auto program = ShaderProgram::from_source(
        { vs_source->data(), vs_source->size() },
        { fs_source->data(), fs_source->size() }
    );

    program->bind();
    glUniform2f(glGetUniformLocation(program->id(), "resolution"), (float)_width, (float)_height);
    glUniform3f(glGetUniformLocation(program->id(), "color"), color.r, color.g, color.b);

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    // Clean up
    glDeleteVertexArrays(1, &va);
    glDeleteBuffers(1, &vb);
    glDeleteBuffers(1, &ib);
}
