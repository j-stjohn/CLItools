cmake_minimum_required(VERSION 3.16)
project(blf)

add_executable(blf)
target_sources(blf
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

target_include_directories(blf PRIVATE includes)

install(TARGETS blf RUNTIME DESTINATION bin)
