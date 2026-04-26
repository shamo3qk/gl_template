#pragma once

#include <cstdint>
#include <string>

#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"

struct GLConfig {
    int major_version = 3;
    int minor_version = 3;
    bool core_profile = true;
};

struct WindowSpec {
    uint32_t width = 800;
    uint32_t height = 600;
    std::string title = "Hello OpenGL";
    bool vsync = true;
};

class App {
public:
    App();
    App(const GLConfig& gl_config, const WindowSpec& window_spec);
    ~App();

    bool is_running() const;
    GLFWwindow* window() const;
private:
    GLFWwindow* _window = nullptr;
    bool _is_running = false;
};
