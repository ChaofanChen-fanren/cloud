project(test)


add_executable(
    server
    echo_server.cpp
)

target_link_libraries(server PRIVATE Net)