#include <cstdlib>
#include <iostream>

#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#define GLEW_NO_GLU
#include "GL/glew.h"

#include "app.hpp"

App::App() {
    if (!glfwInit()) {
        std::cerr << "GLFW initialization failed" << std::endl;
        exit(EXIT_FAILURE);
    }

    GLConfig gl_config {};
    WindowSpec window_spec {};
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, gl_config.major_version);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, gl_config.minor_version);
    glfwWindowHint(GLFW_OPENGL_PROFILE, gl_config.core_profile ? GLFW_OPENGL_CORE_PROFILE : GLFW_OPENGL_COMPAT_PROFILE);
    _window = glfwCreateWindow((int)window_spec.width, (int)window_spec.height, window_spec.title.c_str(), nullptr, nullptr);
    if (!_window) {
        std::cerr << "Window or OpenGL context creation failed" << std::endl;
        glfwTerminate();
        exit(EXIT_FAILURE);
    }
    if (!window_spec.vsync) {
        glfwSwapInterval(0);
    }

    glfwMakeContextCurrent(_window);

    glewInit();

    _is_running = true;
}

App::App(const GLConfig& gl_config, const WindowSpec& window_spec) {
    if (!glfwInit()) {
        std::cerr << "GLFW initialization failed" << std::endl;
        exit(EXIT_FAILURE);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, gl_config.major_version);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, gl_config.minor_version);
    glfwWindowHint(GLFW_OPENGL_PROFILE, gl_config.core_profile ? GLFW_OPENGL_CORE_PROFILE : GLFW_OPENGL_COMPAT_PROFILE);
    _window = glfwCreateWindow((int)window_spec.width, (int)window_spec.height, window_spec.title.c_str(), nullptr, nullptr);
    if (!_window) {
        std::cerr << "Window or OpenGL context creation failed" << std::endl;
        glfwTerminate();
        exit(EXIT_FAILURE);
    }
    if (!window_spec.vsync) {
        glfwSwapInterval(0);
    }

    glfwMakeContextCurrent(_window);

    glewInit();

    _is_running = true;
}

App::~App() {
    glfwDestroyWindow(_window);
    glfwTerminate();
}

bool App::is_running() const {
    return _is_running;
}

GLFWwindow* App::window() const {
    return _window;
}
