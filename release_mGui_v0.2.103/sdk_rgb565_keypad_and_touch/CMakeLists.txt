cmake_minimum_required(VERSION 3.15)
project(mgui_sdk LANGUAGES NONE)

# ==============================================================
# MicroGUI SDK  –  consumer CMakeLists.txt
#
# Usage (from your project's CMakeLists.txt):
#   add_subdirectory(path/to/sdk_xxx)
#   target_link_libraries(my_app PRIVATE mgui::mgui)
# ==============================================================

# ── STEP 1: uncomment exactly ONE line for your target ────────
set(MGUI_LIB "${CMAKE_CURRENT_LIST_DIR}/lib/x86_64/mgui_lib_linux.a")     # Linux   x86_64
#set(MGUI_LIB "${CMAKE_CURRENT_LIST_DIR}/lib/x86_64/mgui_lib_windows.a")  # Windows x86_64
#set(MGUI_LIB "${CMAKE_CURRENT_LIST_DIR}/lib/arm/mgui_lib_arm_m0.a")      # ARM Cortex-M0+  (RP2040)
#set(MGUI_LIB "${CMAKE_CURRENT_LIST_DIR}/lib/arm/mgui_lib_arm_m4f.a")     # ARM Cortex-M4F  (STM32F4 / STM32G4)
#set(MGUI_LIB "${CMAKE_CURRENT_LIST_DIR}/lib/arm/mgui_lib_arm_m7f.a")     # ARM Cortex-M7F  (STM32H7)
# ─────────────────────────────────────────────────────────────

add_library(mgui_sdk STATIC IMPORTED GLOBAL)
add_library(mgui::mgui ALIAS mgui_sdk)

set_target_properties(mgui_sdk PROPERTIES
    IMPORTED_LOCATION             "${MGUI_LIB}"
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_LIST_DIR}/inc"
)

message(STATUS "[mgui sdk] lib=${MGUI_LIB}")
