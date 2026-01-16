# written by Wei Shuai <cpuwolf@gmail.com> 2026 Jan.

cmake_minimum_required(VERSION 3.16)
project(usbfilterscanner VERSION 1.0.0)

cmake_policy(SET CMP0135 NEW) # Sets the default to use extraction time timestamps

#set(CMAKE_CXX_STANDARD 14)
#set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Determine the build type.
if(NOT CMAKE_BUILD_TYPE)
  # CMAKE_BUILD_TYPE should be specified when using Ninja or Unix Makefiles.
  set(CMAKE_BUILD_TYPE Release)
  message(WARNING "No CMAKE_BUILD_TYPE value selected, using ${CMAKE_BUILD_TYPE}")
endif()



#include current directory head files
include_directories(${PROJECT_SOURCE_DIR})

set(SCANNER_SC_SRCS
    usbfilterscanner.cpp
)

source_group(common FILES ${SCANNER_SC_SRCS})

#include current directory head files
include_directories(${PROJECT_SOURCE_DIR})
set(EXECUTABLE_NAME "usbfilterscanner")
set(PRODUCT_NAME "usbfilterscanner")

IF(WIN32)
    #list(APPEND SCANNER_SC_SRCS
    #    resource.h
    #)
    #set(SCANNER_RESOURCES_SRCS
    #    usbfilterscanner.rc
    #)

    # Add your application executable
    add_executable(usbfilterscanner ${SCANNER_RESOURCES_SRCS} ${SCANNER_SC_SRCS})
    # SET_EXECUTABLE_TARGET_PROPERTIES(usbfilterscanner)

    TARGET_COMPILE_OPTIONS(usbfilterscanner PRIVATE "$<$<CONFIG:Release>:/MT>" "$<$<CONFIG:Debug>:/MTd>")

    TARGET_LINK_OPTIONS(usbfilterscanner PRIVATE /DEBUG:FULL)

    target_compile_definitions(usbfilterscanner PUBLIC 
        -D_UNICODE
        -DUNICODE
    )

    # Include directories.
    target_include_directories(usbfilterscanner PRIVATE ${PROJECT_SOURCE_DIR})

    # Link ImGui and its backends to your executable
    #target_link_libraries(usbfilterscanner PUBLIC)

    set(APP_SRC_ROOT
        ${CMAKE_CURRENT_SOURCE_DIR}
    )

    set(APP_ROOT
        ${CMAKE_CURRENT_BINARY_DIR}/$<$<CONFIG:Release>:Release>$<$<CONFIG:Debug>:Debug>
    )
     
endif()