project('opengl_template', 'cpp', default_options: {'cpp_std': 'c++23'})

glfw_dep = dependency(
    'glfw3',
    version: '3.4',
    fallback: 'glfw',
    # default_options: {'display-api': 'wayland'},
)
glew_dep = dependency('glew', version: '2.2.0', fallback: 'glew')
glm_dep = dependency('glm', version: '1.0.1', fallback: 'glm')

src = [
    'src/main.cpp',
    'src/app.cpp',
    'src/shader_program.cpp',
    'src/renderer.cpp',
]

executable(
    'opengl_executable',
    sources: src,
    dependencies: [glfw_dep, glew_dep, glm_dep],
)
