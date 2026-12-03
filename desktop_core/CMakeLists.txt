cmake_minimum_required(VERSION 3.10)

add_executable(desktop_core 
    src/main.cpp 
    src/app.cpp
    src/gate_modes.cpp 
    src/drone_gate_mode.cpp
    src/cli/cli_parser.cpp
    src/cli/cli_command.cpp
    src/cli/commands/setmode.cpp
    src/cli/commands/test.cpp
)

target_compile_features(desktop_core PUBLIC cxx_std_17)
target_include_directories(desktop_core PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")