##
# @file CMakeLists.txt
# @brief Tuya OS T5-AI Thin-Client + Hybrid AI Firmware
#/

set(APP_PATH ${CMAKE_CURRENT_LIST_DIR})
get_filename_component(APP_NAME ${APP_PATH} NAME)

aux_source_directory(${APP_PATH}/src APP_SRC)
set(APP_INC ${APP_PATH}/include)

add_library(${EXAMPLE_LIB})
message(STATUS "EXAMPLE_LIB:${APP_PATH}")

target_sources(${EXAMPLE_LIB}
    PRIVATE
        ${APP_SRC}
)

target_include_directories(${EXAMPLE_LIB}
    PRIVATE
        ${APP_INC}
)


# ---- LVGL Pro generated UI (tuya_home_os_lvgl) ----
set(UI_ROOT ${APP_PATH}/../tuya_home_os_lvgl)
file(GLOB UI_SRC
    ${UI_ROOT}/components/*_gen.c
    ${UI_ROOT}/screens/*_gen.c
    ${UI_ROOT}/tuya_home_os.c
    ${UI_ROOT}/tuya_home_os_gen.c
    ${UI_ROOT}/fonts/*.c
    ${UI_ROOT}/images/*.c
)
target_sources(${EXAMPLE_LIB} PRIVATE ${UI_SRC})
target_include_directories(${EXAMPLE_LIB} PRIVATE ${UI_ROOT})
set_source_files_properties(${UI_SRC} PROPERTIES COMPILE_OPTIONS "-Wno-error;-Wno-deprecated-declarations")

set_source_files_properties(${APP_PATH}/src/tuya_os_ble.c
    PROPERTIES
        INCLUDE_DIRECTORIES "${CMAKE_SOURCE_DIR}/src/tal_bluetooth/nimble/host;${CMAKE_SOURCE_DIR}/src/tal_bluetooth/nimble/include"
)

# LVGL 9.6 deprecates old setters; keep the legacy firmware C compiling.
add_compile_options(-Wno-error=deprecated-declarations)
