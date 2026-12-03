cmake_minimum_required(VERSION 3.30)
project(copy)

add_executable(copy)
target_sources(copy
	PRIVATE
	src/main.c
)
