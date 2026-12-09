cmake_minimum_required(VERSION 3.30)
project(copy)

add_executable(copy)
target_sources(copy
	PRIVATE
	src/main.c
	src/creation.c
	src/modfhelp.c
	src/validation.c

	PUBLIC
	FILE_SET HEADERS
	BASE_DIRS
		includes
	FILES
		includes/creation.h
		includes/modfhelp.h
		includes/validation.h
)

install(TARGETS copy RUNTIME DESTINATION bin)
