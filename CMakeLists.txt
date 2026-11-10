cmake_minimum_required(VERSION 3.20)

enable_testing()

# Set this source directory as the tree root for project.
set(ae2f_ProjRoot ${CMAKE_CURRENT_SOURCE_DIR} CACHE STRING "Tree root for project")
set(ae2f_BinRoot ${CMAKE_CURRENT_BINARY_DIR} CACHE STRING "Tree root for project")
set(ae2f_submod  .submod CACHE STRING "Relative path to submodule (subdirectory)")
set(ae2f_CoreScript_Wh ${ae2f_ProjRoot}/${ae2f_submod}/ae2f/CoreScript)
set(ae2f_host "http://talkischeap.work.gd/" CACHE STRING "Default git host for fetching.")

# Execute git to fetch CoreScript when repository does not exist
if(NOT EXISTS ${ae2f_CoreScript_Wh})
	execute_process(
		COMMAND git clone ${ae2f_host}/ae2f/CoreScript
		${ae2f_CoreScript_Wh}
		)
endif()

# add subdirectory
if(NOT TARGET ae2f::CoreScript)
	add_subdirectory(${ae2f_CoreScript_Wh} ${ae2f_BinRoot}/${ae2f_submod}/ae2f/CoreScript)
endif()

project(ae2f-num VERSION 0)

ae2f_CoreLibFetch(ae2f Pat master)
ae2f_Macro_init(1 300 300)

ae2f_Macro_Lib_V2_REL(
	ae2f num INTERFACE
	${PROJECT_SOURCE_DIR}/src/	"it-does-cast-a-thing-like-int-and-float"
	${PROJECT_SOURCE_DIR}/src/	"*.c*"
	inc/.ae2f/num	".h"
	${PROJECT_SOURCE_DIR}/cfg/num.cmake.in
	inc ON
	)

target_link_libraries(ae2f-num INTERFACE ae2f::Pat)

target_include_directories(
	ae2f-num INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
	)

ae2f_CoreTestTentVerbose(ae2f-num ./test/dummy/)
ae2f_CoreTestTentVerbose(ae2f-num ./test/int/)
ae2f_CoreTestTentVerbose(ae2f-num ./test/flt/)
