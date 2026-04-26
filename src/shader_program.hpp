#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <expected>
#include <string_view>

#define GLEW_NO_GLU
#include "GL/glew.h"

constexpr std::uintmax_t MAX_SHADER_FILE_SIZE = 1024 * 1024; // 1 MiB

enum class ReadShaderError {
    ReadFailed,
    PermissionDenied,
    NotFound,
    ExceedFileSizeLimit,
    NotRegularFile
};

std::expected<std::string, ReadShaderError> read_shader(const std::filesystem::path& path);

enum class ProgramCreationError {
    CompilationFailed,
    LinkingFailed,
};

struct Stages {
    GLuint vertex = 0;
    std::optional<GLuint> tess_control = std::nullopt;
    std::optional<GLuint> tess_eval = std::nullopt;
    std::optional<GLuint> geometry = std::nullopt;
    GLuint fragment = 0;
};

class ShaderProgram {
public:
    static std::expected<ShaderProgram, ProgramCreationError> from_source(
        std::string_view vertex,
        std::string_view fragment,
        std::optional<std::string_view> tess_control = std::nullopt,
        std::optional<std::string_view> tess_eval = std::nullopt,
        std::optional<std::string_view> geometry = std::nullopt
    );

#if 0
    ShaderProgram(ShaderProgram&& other);
    ShaderProgram& operator=(ShaderProgram&& other);
#endif
    ~ShaderProgram();
    explicit ShaderProgram(const Stages& stages, GLuint id);

    GLuint id() const;
    void bind() const;
    void unbind() const;
private:
    ShaderProgram(const ShaderProgram& other) = delete;
    ShaderProgram& operator=(const ShaderProgram& other) = delete;

    Stages _stages = {};
    GLuint _id = 0;
};
