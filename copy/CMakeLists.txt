cmake_minimum_required(VERSION 3.30)
project(copy)

add_executable(copy)
target_sources(copy
	PRIVATE
	src/main.c
	src/error.c
	src/modifiers.c

	PUBLIC
	FILE_SET HEADERS
	BASE_DIRS
		includes
	FILES
		includes/error.h
		includes/modifiers.h
)

install(TARGETS copy RUNTIME DESTINATION bin)
