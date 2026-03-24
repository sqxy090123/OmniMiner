cmake_minimum_required(VERSION 3.10)
project(OmniMiner VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -O3")

# 依赖库路径（需通过命令行或GUI设置）
set(RANDOMX_DIR "" CACHE PATH "Path to RandomX library")
set(WINRING0_DIR "" CACHE PATH "Path to WinRing0 library")
set(GTK3_DIR "" CACHE PATH "Path to GTK3 installation (Windows only)")

# 可选：查找OpenCL
find_package(OpenCL)
if(OpenCL_FOUND)
    message(STATUS "OpenCL found, GPU mining will be enabled.")
    add_definitions(-DGPU_ENABLED)
endif()

# 头文件基本路径
include_directories(${CMAKE_SOURCE_DIR}/src)

# 平台差异处理
if(WIN32)
    # Windows下必须手动指定所有依赖路径
    if(NOT RANDOMX_DIR)
        message(FATAL_ERROR "Please set RANDOMX_DIR")
    endif()
    if(NOT WINRING0_DIR)
        message(FATAL_ERROR "Please set WINRING0_DIR")
    endif()
    if(NOT GTK3_DIR)
        message(FATAL_ERROR "Please set GTK3_DIR")
    endif()

    include_directories(${RANDOMX_DIR}/src)
    include_directories(${WINRING0_DIR}/inc)

    # 查找GTK3库（假设典型结构）
    set(GTK3_INCLUDE_DIR ${GTK3_DIR}/include)
    set(GTK3_LIBRARY_DIR ${GTK3_DIR}/lib)

    # 需要包含的具体头文件目录（根据GTK3版本调整）
    include_directories(${GTK3_INCLUDE_DIR}/gtk-3.0)
    include_directories(${GTK3_INCLUDE_DIR}/glib-2.0)
    include_directories(${GTK3_INCLUDE_DIR}/glib-2.0/include)
    include_directories(${GTK3_INCLUDE_DIR}/gio-win32-2.0)

    # 查找库
    find_library(GTK3_LIBRARY NAMES gtk-3 libgtk-3 PATHS ${GTK3_LIBRARY_DIR})
    find_library(GDK3_LIBRARY NAMES gdk-3 libgdk-3 PATHS ${GTK3_LIBRARY_DIR})
    find_library(GOBJECT_LIBRARY NAMES gobject-2.0 PATHS ${GTK3_LIBRARY_DIR})
    find_library(GIO_LIBRARY NAMES gio-2.0 PATHS ${GTK3_LIBRARY_DIR})
    find_library(GLIB_LIBRARY NAMES glib-2.0 PATHS ${GTK3_LIBRARY_DIR})

    set(GTK3_LIBRARIES ${GTK3_LIBRARY} ${GDK3_LIBRARY} ${GOBJECT_LIBRARY} ${GIO_LIBRARY} ${GLIB_LIBRARY})

    # 库文件（Windows下可能为.lib）
    set(LIBS
        ${RANDOMX_DIR}/librandomx.a   # 若为.lib则改成 .lib
        ${WINRING0_DIR}/lib/WinRing0.lib
        ${GTK3_LIBRARIES}
        curl
        ws2_32  # Windows socket
        pthread  # 若用MinGW
    )
else()
    # Linux/Unix: 使用pkg-config
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GTK3 REQUIRED gtk+-3.0)

    include_directories(${RANDOMX_DIR}/src)
    include_directories(${WINRING0_DIR}/inc)
    include_directories(${GTK3_INCLUDE_DIRS})

    set(LIBS
        ${RANDOMX_DIR}/librandomx.a
        ${WINRING0_DIR}/lib/WinRing0.a
        ${GTK3_LIBRARIES}
        curl
        pthread
    )
endif()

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

if(OpenCL_FOUND)
    list(APPEND LIBS ${OpenCL_LIBRARIES})
endif()

add_executable(omniminer ${SOURCES})
target_link_libraries(omniminer ${LIBS})

if(WIN32)
    target_compile_definitions(omniminer PRIVATE _WIN32)
    # 可选：添加资源文件
    # target_sources(omniminer PRIVATE src/resources.rc)
endif()