project(Net)

aux_source_directory(. NET_SRC)

add_library(Net ${NET_SRC})
target_include_directories(Net PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
