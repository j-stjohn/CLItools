cmake_minimum_required(VERSION 3.30)
project(copy)

add_executable(copy)
target_sources(copy
	PRIVATE
	src/main.c
	src/error.c

	PUBLIC
	FILE_SET HEADERS
	BASE_DIRS
		includes
	FILES
		includes/error.h
)

install(TARGETS copy RUNTIME DESTINATION bin)
