cmake_minimum_required(VERSION 3.10)
project(client LANGUAGES C)

# IP and port from build_client via -D, defaults below
if(NOT DEFINED CLIENT_ADDR1)
  set(CLIENT_ADDR1 192)
  set(CLIENT_ADDR2 168)
  set(CLIENT_ADDR3 10)
  set(CLIENT_ADDR4 230)
  set(CLIENT_PORT 44565)
  set(CLIENT_PORT_TWO 45845)
endif()

add_executable(client WIN32 client.c)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

target_compile_definitions(client PRIVATE
  CLIENT_ADDR1=${CLIENT_ADDR1}
  CLIENT_ADDR2=${CLIENT_ADDR2}
  CLIENT_ADDR3=${CLIENT_ADDR3}
  CLIENT_ADDR4=${CLIENT_ADDR4}
  CLIENT_PORT=${CLIENT_PORT}
  CLIENT_PORT_TWO=${CLIENT_PORT_TWO}
)

target_link_libraries(client PRIVATE ws2_32 user32 gdi32 kernel32)
