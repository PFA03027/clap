cmake_minimum_required(VERSION 3.16)
project(
    clap
    #
    DESCRIPTION "Command Line Arguments Parser"
    LANGUAGES CXX
    VERSION 1.0.0
)

enable_testing()

# message("[BUILD] ${BUILD_CONFIG}")
# include(${BUILD_CONFIG}.cmake)

add_subdirectory(clap)
# add_subdirectory(sample EXCLUDE_FROM_ALL)
