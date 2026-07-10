cmake_minimum_required(VERSION 3.20)

project(ai-cli)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# llama.cpp
add_subdirectory(llama.cpp)


# our executable
add_executable(ai-cli

    src/main.cpp

    src/cli.cpp

    src/llm/model.cpp
    src/llm/chat.cpp

    src/config/config.cpp
)


target_include_directories(ai-cli PRIVATE

    llama.cpp/include
    llama.cpp/common
)


target_link_libraries(ai-cli PRIVATE

    llama
)
