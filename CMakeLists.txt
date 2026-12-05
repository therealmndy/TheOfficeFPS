cmake_minimum_required (VERSION 3.8)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("TheOfficeFPS")

add_executable (TheOfficeFPS "source/Main.cpp" "source/glad.c" "source/Shader.cpp" "source/Texture.cpp" "source/Camera.cpp" "source/Game.cpp"  "source/Camera.h" "source/Game.h"  "source/Shader.h" "source/Texture.h" "source/Data.h")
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

add_custom_command(TARGET TheOfficeFPS POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/source/container.png"
        "$<TARGET_FILE_DIR:TheOfficeFPS>/container.png"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/source/shader"
        "$<TARGET_FILE_DIR:TheOfficeFPS>/shader"
)