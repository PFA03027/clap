cmake_minimum_required(VERSION 3.16)


add_custom_target(build-test)

add_executable(clap_sample clap_sample.cpp)
target_include_directories( clap_sample  PRIVATE ../inc )
target_compile_options(clap_sample PUBLIC  -Wall -Wconversion -Wsign-conversion -Werror)
target_link_libraries(clap_sample clap )
add_dependencies(build-test clap_sample)
add_test(NAME clap_sample COMMAND $<TARGET_FILE:clap_sample>)

add_executable(clap_sample_secondary_parser clap_sample_secondary_parser.cpp)
target_include_directories( clap_sample_secondary_parser  PRIVATE ../inc )
target_compile_options(clap_sample_secondary_parser PUBLIC  -Wall -Wconversion -Wsign-conversion -Werror)
target_link_libraries(clap_sample_secondary_parser clap )
add_dependencies(build-test clap_sample_secondary_parser)
add_test(NAME clap_sample_secondary_parser COMMAND $<TARGET_FILE:clap_sample_secondary_parser>)

