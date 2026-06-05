cmake_minimum_required(VERSION 3.16)
project(SoftwareRenderer C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Core include directory
set(PROJECT_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/include)

# Core sources (auto-discovered)
file(GLOB CORE_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/src/*.c
)

add_library(core STATIC ${CORE_SOURCES})
target_include_directories(core PUBLIC ${PROJECT_INCLUDE_DIR})

# Platform abstraction layer
add_library(platform STATIC)

target_include_directories(platform PUBLIC 
    ${PROJECT_INCLUDE_DIR}
    ${CMAKE_SOURCE_DIR}/platform/x11
)

# -------------------------
# X11 backend (Linux)
# -------------------------
if(UNIX AND NOT APPLE)

    file(GLOB X11_SOURCES CONFIGURE_DEPENDS
        ${CMAKE_SOURCE_DIR}/platform/x11/*.c
    )

    target_sources(platform PRIVATE ${X11_SOURCES})

    find_package(X11 REQUIRED)

    # Core X11
    target_include_directories(platform PUBLIC
        ${X11_INCLUDE_DIR}
    )

    # Full X11 linking (portable across distros)
    target_link_libraries(platform PUBLIC
        ${X11_LIBRARIES}
        X11
        Xext
        Xrandr
        Xrender
        Xi
    )

    target_compile_definitions(platform PUBLIC PLATFORM_X11=1)

endif()

add_executable(SoftwareRenderer
    src/main.c
)

target_link_libraries(SoftwareRenderer PRIVATE core platform)
