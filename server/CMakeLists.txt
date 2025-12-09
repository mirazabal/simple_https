project (server_https)

add_executable(server_https main.c)

target_link_libraries(server_https
                     PUBLIC
                     -lssl)

