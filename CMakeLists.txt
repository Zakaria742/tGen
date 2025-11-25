cmake_minimum_required( VERSION 3.21 )

project(tableGen)

set(SOURCES ./src/main.c ./src/gen.c)
set(HEADERS ./include/gen.h)
add_executable(tGen ${SOURCES} ${HEADERS})
target_compile_options(tGen PRIVATE -g -Wall -Wextra)
