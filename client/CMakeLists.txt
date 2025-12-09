project (client_https)

add_executable(client_https main.c)

target_link_libraries(client_https
                     PUBLIC
                     -lssl)

