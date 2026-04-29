#include <expected>
#include <filesystem>
#include <vector>
#include <utility>

#include "shader_program.hpp"

std::expected<std::string, ReadShaderError> read_shader(const std::filesystem::path& path) {
    if (!std::filesystem::exists(path)) {
        return std::unexpected { ReadShaderError::NotFound };
    }

    if (!std::filesystem::is_regular_file(path)) {
        return std::unexpected { ReadShaderError::NotRegularFile };
    }

    std::filesystem::perms perms = std::filesystem::status(path).permissions();
    if (!static_cast<bool>(perms & std::filesystem::perms::owner_read)) {
        return std::unexpected { ReadShaderError::PermissionDenied };
    }

    auto file_size = std::filesystem::file_size(path);
    if (file_size > MAX_SHADER_FILE_SIZE) {
        return std::unexpected { ReadShaderError::ExceedFileSizeLimit };
    }

    FILE* file = fopen(path.c_str(), "rb");
    if (!file) {
        return std::unexpected { ReadShaderError::ReadFailed };
    }

    std::vector<uint8_t> buffer;
    buffer.reserve(file_size);
    size_t n = fread(buffer.data(), sizeof(uint8_t), MAX_SHADER_FILE_SIZE, file);
    if (ferror(file) || n != file_size) {
        fclose(file);
        return std::unexpected { ReadShaderError::ReadFailed };
    }

    fclose(file);

    return std::string { reinterpret_cast<char*>(buffer.data()), n };
}

ShaderProgram::ShaderProgram(const Stages& stages, GLuint id) : _stages(stages), _id(id) {}

std::expected<ShaderProgram, ProgramCreationError> ShaderProgram::from_source(
    std::string_view vertex,
    std::string_view fragment,
    std::optional<std::string_view> tess_control,
    std::optional<std::string_view> tess_eval,
    std::optional<std::string_view> geometry
) {
    GLuint program = glCreateProgram();

    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    const GLchar* vs_source = vertex.data();
    glShaderSource(vs, 1, &vs_source, nullptr);
    glCompileShader(vs);
    glAttachShader(program, vs);

    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
    const GLchar* fs_source = fragment.data();
    glShaderSource(fs, 1, &fs_source, nullptr);
    glCompileShader(fs);
    glAttachShader(program, fs);

    GLuint tess_control_shader;
    if (tess_control.has_value()) {
        tess_control_shader = glCreateShader(GL_TESS_CONTROL_SHADER);
        const GLchar* tess_control_source = tess_control->data();
        glShaderSource(tess_control_shader, 1, &tess_control_source, nullptr);
        glCompileShader(tess_control_shader);
        glAttachShader(program, tess_control_shader);
    }

    GLuint tess_eval_shader;
    if (tess_eval.has_value()) {
        tess_eval_shader = glCreateShader(GL_TESS_EVALUATION_SHADER);
        const GLchar* tess_eval_source = tess_eval->data();
        glShaderSource(tess_eval_shader, 1, &tess_eval_source, nullptr);
        glCompileShader(tess_eval_shader);
        glAttachShader(program, tess_eval_shader);
    }

    GLuint gs;
    if (geometry.has_value()) {
        gs = glCreateShader(GL_GEOMETRY_SHADER);
        const GLchar* gs_source = geometry->data();
        glShaderSource(gs, 1, &gs_source, nullptr);
        glCompileShader(gs);
        glAttachShader(program, gs);
    }

    glLinkProgram(program);

    Stages stages {
        .vertex = vs,
        .tess_control = tess_control.has_value() ? std::optional { tess_control_shader } : std::nullopt,
        .tess_eval = tess_eval.has_value() ? std::optional { tess_eval_shader } : std::nullopt,
        .geometry = geometry.has_value() ? std::optional { gs } : std::nullopt,
        .fragment = fs,
    };

    return std::expected<ShaderProgram, ProgramCreationError> { std::in_place, stages, program };
}

ShaderProgram::ShaderProgram(ShaderProgram&& other)
    : _stages(other._stages), _id(other._id)
{
    other._id = 0;
    other._stages = {};
}

ShaderProgram& ShaderProgram::operator=(ShaderProgram&& other) {
    this->~ShaderProgram();

    _id = other._id;
    other._id = 0;

    _stages = other._stages;
    other._stages = {};

    return *this;
}

ShaderProgram::~ShaderProgram() {
    glDeleteShader(_stages.vertex);
    glDeleteShader(_stages.fragment);
    if (_stages.tess_control.has_value())
        glDeleteShader(_stages.tess_control.value());
    if (_stages.tess_eval.has_value())
        glDeleteShader(_stages.tess_eval.value());
    if (_stages.geometry.has_value())
        glDeleteShader(_stages.geometry.value());
    glDeleteProgram(_id);
}

GLuint ShaderProgram::id() const {
    return _id;
}

void ShaderProgram::bind() const {
    glUseProgram(_id);
}
void ShaderProgram::unbind() const {
    glUseProgram(0);
}
