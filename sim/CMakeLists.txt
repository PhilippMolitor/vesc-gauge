# Browser simulator: the generated UI, LVGL and the Dashboard library built with Emscripten
# (docs/ui.md, Simulator). Configure with emcmake; scripts/sim.sh does it all.
cmake_minimum_required(VERSION 3.16)
project(vescgauge_sim C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)

set(REPO ${CMAKE_CURRENT_LIST_DIR}/..)
set(LVGL_DIR "" CACHE PATH "LVGL source tree, same version as platformio.ini")
set(SIM_GEN_DIR "" CACHE PATH "Folder with the generated sim_subjects.c")

set(LV_BUILD_CONF_PATH ${CMAKE_CURRENT_LIST_DIR}/lv_conf.h CACHE PATH "" FORCE)
set(LV_BUILD_LVGL_H_SIMPLE_INCLUDE ON CACHE BOOL "" FORCE)
set(CONFIG_LV_BUILD_DEMOS OFF CACHE BOOL "" FORCE)
set(CONFIG_LV_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CONFIG_LV_USE_THORVG_INTERNAL OFF CACHE BOOL "" FORCE)

add_compile_options(-sUSE_SDL=2)
add_subdirectory(${LVGL_DIR} lvgl)

file(GLOB_RECURSE UI_SOURCES CONFIGURE_DEPENDS ${REPO}/lib/ui/*.c)
list(FILTER UI_SOURCES EXCLUDE REGEX "/preview-(build|bin)/")

add_executable(vescgauge_sim
  ${CMAKE_CURRENT_LIST_DIR}/sim_main.cpp
  ${SIM_GEN_DIR}/sim_subjects.c
  ${REPO}/lib/Dashboard/src/dashboard.cpp
  ${REPO}/lib/Dashboard/src/bms_view.cpp
  ${UI_SOURCES}
)
target_include_directories(vescgauge_sim PRIVATE
  ${REPO}/lib/ui
  ${REPO}/lib/Dashboard/src
  ${REPO}/src
  ${CMAKE_CURRENT_LIST_DIR}
)
target_compile_definitions(vescgauge_sim PRIVATE LV_LVGL_H_INCLUDE_SIMPLE)
target_link_libraries(vescgauge_sim PRIVATE lvgl)
set_target_properties(vescgauge_sim PROPERTIES OUTPUT_NAME vescgauge SUFFIX ".js")
target_link_options(vescgauge_sim PRIVATE
  -sUSE_SDL=2
  -sALLOW_MEMORY_GROWTH=1
  -sINITIAL_MEMORY=33554432
  -sMODULARIZE=0
  -sEXPORTED_RUNTIME_METHODS=ccall,cwrap
  -sEXPORTED_FUNCTIONS=_main,_sim_subject_set,_sim_subject_get,_sim_input_set,_sim_inputs_live,_sim_scale_set,_sim_load_screen,_sim_show_page,_sim_pointer,_sim_screen
)
