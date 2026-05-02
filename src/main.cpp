#include <cstdint>
#include <cstdlib>
#include <expected>
#include <filesystem>
#include <string>
#include <iostream>
#include <string_view>

#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#define GLEW_NO_GLU
#include "GL/glew.h"

#include "app.hpp"
#include "shader_program.hpp"

constexpr uint32_t WIDTH = 1920;
constexpr uint32_t HEIGHT = 1200;

int main() {
    GLConfig config {
        .major_version = 3,
        .minor_version = 3,
        .core_profile = true,
    };
    WindowSpec spec {
        .width = WIDTH,
        .height = HEIGHT,
        .title = "Hello OpenGL",
        .vsync = false,
    };
    App app { config, spec };

    glfwSetKeyCallback(app.window(), [](GLFWwindow* window, int key, int scancode, int action, int mod) {
        if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }
    });

    // Vertex shader source
    std::expected<std::string, ReadShaderError> vs_source = read_shader("assets/shaders/shader.vert.glsl");
    if (!vs_source.has_value()) {
        std::cerr << "Failed read vertex shader" << std::endl;
        return EXIT_FAILURE;
    }

    // Fragment shader source
    std::expected<std::string, ReadShaderError> fs_source = read_shader("assets/shaders/shader.frag.glsl");
    if (!fs_source.has_value()) {
        std::cerr << "Failed read fragment shader" << std::endl;
        return EXIT_FAILURE;
    }

    // Shader program
    std::expected<ShaderProgram, ProgramCreationError> program = ShaderProgram::from_source(
        { vs_source->data(), vs_source->size() },
        { fs_source->data(), fs_source->size() }
    );
    if (!program.has_value()) {
        std::cerr << "Failed create program" << std::endl;
        return EXIT_FAILURE;
    }

    float vertices[] = {
         1.0,  1.0, 1.0, 1.0,
        -1.0,  1.0, 1.0, 1.0,
        -1.0, -1.0, 1.0, 1.0,
         1.0, -1.0, 1.0, 1.0
    };
    uint32_t indices[] = {
        0, 1, 2,
        2, 3, 0
    };

    // Vertex array
    GLuint va;
    glCreateVertexArrays(1, &va);
    glBindVertexArray(va);

    // Vertex buffer
    GLuint vb;
    glGenBuffers(1, &vb);
    glBindBuffer(GL_ARRAY_BUFFER, vb);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Vertex attribute layout
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, false, 4 * sizeof(float), 0);

    // Index buffer
    GLuint ib;
    glGenBuffers(1, &ib);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ib);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    float time = 0.0;
    float current_time, last_time;
    current_time = last_time = glfwGetTime();
    float ts;
    auto last_wtime = std::filesystem::last_write_time("assets/shaders/shader.frag.glsl");
    while (!glfwWindowShouldClose(app.window())) {
        current_time = glfwGetTime();
        ts = current_time - last_time;
        last_time = current_time;
        time += ts;

        int width, height;
        glfwGetWindowSize(app.window(), &width, &height);

        double xpos, ypos;
        glfwGetCursorPos(app.window(), &xpos, &ypos);
        ypos = (double)height - ypos;

        glClearColor(0.0, 0.0, 0.0, 1.0);
        glfwPollEvents();

        auto current_wtime = std::filesystem::last_write_time("assets/shaders/shader.frag.glsl");
        if (current_wtime != last_wtime) {
            last_wtime = current_wtime;

            std::expected<std::string, ReadShaderError> fs_source = read_shader("assets/shaders/shader.frag.glsl");
            std::expected<ShaderProgram, ProgramCreationError> new_program = ShaderProgram::from_source(
                { vs_source->data(), vs_source->size() },
                { fs_source->data(), fs_source->size() }
            );
            if (new_program.has_value()) {
                program = std::move(new_program);
            }
        }

        program->bind();
        glUniform1f(glGetUniformLocation(program->id(), "ts"), ts);
        glUniform1f(glGetUniformLocation(program->id(), "time"), time);
        glUniform2f(glGetUniformLocation(program->id(), "resolution"), (float)width, (float)height);
        glUniform2f(glGetUniformLocation(program->id(), "mouse"), (float)xpos, (float)ypos);

        glBindVertexArray(va);
        glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(uint32_t), GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(app.window());
    }

    glDeleteVertexArrays(1, &va);
    glDeleteBuffers(1, &vb);
    glDeleteBuffers(1, &ib);

    return EXIT_SUCCESS;
}
