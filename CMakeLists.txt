cmake_minimum_required(VERSION 3.20)

project(test_comm2 CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON) 
set(CMAKE_CXX_STANDARD 20)

find_package(Threads REQUIRED)
find_package(httplib REQUIRED)

add_compile_options(-g -O0)

set(PROJ_SRCS

)
set(EXEC_NAME ${PROJECT_NAME})

add_executable(${EXEC_NAME}
main.cpp
${PROJ_SRCS}
)

set_target_properties(${EXEC_NAME} PROPERTIES LINKER_LANGUAGE CXX)
target_link_options(${EXEC_NAME} PRIVATE -static-libstdc++)

target_include_directories(${EXEC_NAME} PUBLIC include)

target_link_libraries(${EXEC_NAME} Threads::Threads httplib::httplib)
