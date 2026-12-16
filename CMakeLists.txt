cmake_minimum_required(VERSION 3.16)
project(LoveAuthExample VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(LOVEAUTH_PACK_EXE "${CMAKE_CURRENT_SOURCE_DIR}/tools/LoveAuthPack.exe")
set(LOVEAUTH_VMPGEN_EXE "${CMAKE_CURRENT_SOURCE_DIR}/tools/LoveAuthVmpGen.exe")
set(LOVEAUTH_RES_MANIFEST "${CMAKE_CURRENT_SOURCE_DIR}/resources/manifest.json")
set(LOVEAUTH_RES_KEYFILE "${CMAKE_CURRENT_SOURCE_DIR}/resources/rx_key.local")
set(LOVEAUTH_RES_BLOBS_DIR "${CMAKE_CURRENT_BINARY_DIR}/res_blobs")
set(LOVEAUTH_RES_RC "${CMAKE_CURRENT_BINARY_DIR}/resources_blob.rc")

set(EXAMPLE_SOURCES src/main.cpp)

if (EXISTS "${LOVEAUTH_RES_MANIFEST}" AND EXISTS "${LOVEAUTH_PACK_EXE}")
    execute_process(
        COMMAND "${LOVEAUTH_PACK_EXE}"
            --manifest "${LOVEAUTH_RES_MANIFEST}"
            --key-file "${LOVEAUTH_RES_KEYFILE}"
            --out-dir "${LOVEAUTH_RES_BLOBS_DIR}"
            --rc-out "${LOVEAUTH_RES_RC}"
        RESULT_VARIABLE PACK_RC
    )
    if (NOT PACK_RC EQUAL 0)
        message(FATAL_ERROR "[LoveAuthExample] LoveAuthPack.exe failed during configure (rc=${PACK_RC})")
    endif()

    add_custom_target(LoveAuthExamplePackRes ALL
        COMMAND "${LOVEAUTH_PACK_EXE}"
            --manifest "${LOVEAUTH_RES_MANIFEST}"
            --key-file "${LOVEAUTH_RES_KEYFILE}"
            --out-dir "${LOVEAUTH_RES_BLOBS_DIR}"
            --rc-out "${LOVEAUTH_RES_RC}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        COMMENT "[LoveAuthExample] Encrypting RCDATA resources via LoveAuthPack.exe (Zero-Magic RCDATA)..."
    )
    list(APPEND EXAMPLE_SOURCES "${LOVEAUTH_RES_RC}")
endif()

add_executable(LoveAuthExample ${EXAMPLE_SOURCES})

if (TARGET LoveAuthExamplePackRes)
    add_dependencies(LoveAuthExample LoveAuthExamplePackRes)
endif()

target_include_directories(LoveAuthExample PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_directories(LoveAuthExample PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/lib
)

target_link_libraries(LoveAuthExample PRIVATE
    LoveAuth
    winhttp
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
        $<$<CONFIG:Release>:/OPT:REF /OPT:ICF /DEBUG:NONE /RELEASE /Brepro /MAP:${CMAKE_CURRENT_SOURCE_DIR}/LoveAuthExample.map>
    )
    set_target_properties(LoveAuthExample PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}"
    )

    if (EXISTS "${LOVEAUTH_VMPGEN_EXE}")
        add_custom_command(TARGET LoveAuthExample POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E echo "[LoveAuthExample] Generating VMProtect project (.vmp) via LoveAuthVmpGen.exe..."
            COMMAND "${LOVEAUTH_VMPGEN_EXE}"
                --map "${CMAKE_CURRENT_SOURCE_DIR}/LoveAuthExample.map"
                --input "LoveAuthExample.exe"
                --output "LoveAuthExample_vmp.exe"
                --vmp-out "${CMAKE_CURRENT_SOURCE_DIR}/LoveAuthExample.exe.vmp"
                --extra-ultra "ProtectedFeatureDemo"
                --auto-run-vmp
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            COMMENT "[LoveAuthExample] Running LoveAuthVmpGen.exe post-build..."
        )
    endif()
endif()
