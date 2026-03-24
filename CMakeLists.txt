cmake_minimum_required(VERSION 3.10)
project(OmniMiner VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -O3")

# 依赖库路径（根据实际安装位置修改）
set(RANDOMX_DIR "/path/to/randomx")
set(WINRING0_DIR "/path/to/WinRing0")
set(GTK3_DIR "/path/to/gtk3")

# 查找GTK3
find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK3 REQUIRED gtk+-3.0)

# 可选：查找OpenCL
find_package(OpenCL)
if(OpenCL_FOUND)
    message(STATUS "OpenCL found, GPU mining will be enabled.")
    add_definitions(-DGPU_ENABLED)
endif()

# 头文件
include_directories(${CMAKE_SOURCE_DIR}/src)
include_directories(${RANDOMX_DIR}/src)
include_directories(${WINRING0_DIR}/inc)
include_directories(${GTK3_INCLUDE_DIRS})

# 源文件
set(SOURCES
    src/main.c
    src/config.c
    src/miner.c
    src/cpu_miner.c
    src/gpu_miner.c
    src/gui.c
    src/utils.c
)

# 库文件
set(LIBS
    ${RANDOMX_DIR}/librandomx.a
    ${WINRING0_DIR}/lib/WinRing0.a  # Windows下为.lib
    ${GTK3_LIBRARIES}
    curl
    pthread
)

if(OpenCL_FOUND)
    list(APPEND LIBS ${OpenCL_LIBRARIES})
endif()

add_executable(omniminer ${SOURCES})
target_link_libraries(omniminer ${LIBS})

if(WIN32)
    # Windows特定设置
    target_compile_definitions(omniminer PRIVATE _WIN32)
    # 添加资源文件（图标等）
    # target_sources(omniminer PRIVATE src/resources.rc)
endif()