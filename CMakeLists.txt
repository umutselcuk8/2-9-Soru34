cmake_minimum_required(VERSION 4.3)
project(projeSoru34 C)

set(CMAKE_C_STANDARD 23)

add_executable(projeSoru34 main.c)
# words.txt dosyasını programın çalıştığı klasöre kopyala
configure_file(${CMAKE_SOURCE_DIR}/words.txt ${CMAKE_BINARY_DIR}/words.txt COPYONLY)
