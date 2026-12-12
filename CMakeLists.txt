cmake_minimum_required(VERSION 3.16)
project(LoveAuthExample VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(LoveAuthExample src/main.cpp)

target_include_directories(LoveAuthExample PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_directories(LoveAuthExample PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/lib
)

target_link_libraries(LoveAuthExample PRIVATE
    LoveAuth
    wininet
    bcrypt
    crypt32
    user32
)

if (MSVC)
    set_property(TARGET LoveAuthExample PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreadedDLL")
    target_compile_options(LoveAuthExample PRIVATE
        /W4 /EHsc /permissive- /utf-8 /GR- /GS /guard:cf /Gw /Gy /Brepro
        $<$<CONFIG:Release>:/O2 /Ob2 /Oi /Ot /DNDEBUG>
    )
    target_link_options(LoveAuthExample PRIVATE
        /GUARD:CF /DYNAMICBASE /HIGHENTROPYVA /NXCOMPAT /CETCOMPAT
        $<$<CONFIG:Release>:/OPT:REF /OPT:ICF /DEBUG:NONE /RELEASE /Brepro>
    )
    set_target_properties(LoveAuthExample PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}"
    )
endif()
