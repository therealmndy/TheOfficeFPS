cmake_minimum_required (VERSION 3.8)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("TheOfficeFPS")

add_executable (TheOfficeFPS "source/Main.cpp" "source/glad.c" "source/engine/Shader.cpp" "source/engine/Texture.cpp" "source/engine/Camera.cpp" "source/Game.cpp"  "source/engine/Camera.h" "source/Game.h"  "source/engine/Shader.h" "source/engine/Texture.h" "source/Data.h" "source/engine/Mesh.h" "source/engine/Mesh.cpp" "source/engine/RenderScene.h" "source/engine/Window.cpp" "source/engine/Window.h"  )
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/glfw")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/glm")

target_include_directories(TheOfficeFPS PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/source"
)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET TheOfficeFPS PROPERTY CXX_STANDARD 20)
endif()

find_package(OpenGL REQUIRED)
target_link_libraries(TheOfficeFPS PUBLIC
    OpenGL::GL
    glfw
    glm::glm
)

add_custom_target(CopyRuntimeFiles
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "${CMAKE_BINARY_DIR}/assets"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/source/shader"
        "${CMAKE_BINARY_DIR}/shader"
)

add_dependencies(TheOfficeFPS CopyRuntimeFiles)