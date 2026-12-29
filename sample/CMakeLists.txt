cmake_minimum_required(VERSION 3.16)


add_custom_target(build-test)

set(SOURCES clap_sample.cpp)

add_executable(clap_sample ${SOURCES})
target_include_directories( clap_sample  PRIVATE ../inc )
target_compile_options(clap_sample PUBLIC  -Wall -Wconversion -Wsign-conversion -Werror)
target_link_libraries(clap_sample clap )
add_dependencies(build-test clap_sample)
add_test(NAME clap_sample COMMAND $<TARGET_FILE:clap_sample>)

