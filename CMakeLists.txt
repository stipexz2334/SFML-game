cmake_minimum_required(VERSION 3.16)
project(SFMLApp VERSION 3.0.2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Path to your dynamic SFML installation (built with static runtime)
set(SFML_ROOT "/home/tomasz/Documents/SFML-dynamic-static-runtime")

add_executable(sfml_app main.cpp)

# Include SFML headers
target_include_directories(sfml_app PRIVATE "${SFML_ROOT}/include")

# Link directly against the .dll files (no import libraries needed)
target_link_libraries(sfml_app PRIVATE
    "${SFML_ROOT}/bin/sfml-graphics-3.dll"
    "${SFML_ROOT}/bin/sfml-window-3.dll"
    "${SFML_ROOT}/bin/sfml-system-3.dll"
)

# Embed the GCC runtime into the executable (so no external MinGW DLLs needed)
if(MINGW)
    target_link_options(sfml_app PRIVATE -static -static-libgcc -static-libstdc++)
endif()