cmake_minimum_required(VERSION 3.20)
project(UARMS
    VERSION 0.1.0
    DESCRIPTION "University Academic Record Management System"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---------------------------------------------------------------------------
# MySQL C API
# Point MYSQL_ROOT at your MySQL install (the folder containing include/ and lib/).
#   cmake --preset default -DMYSQL_ROOT="C:/Program Files/MySQL/MySQL Server 8.0"
# or set the MYSQL_ROOT environment variable once.
# ---------------------------------------------------------------------------
if(NOT MYSQL_ROOT)
    if(DEFINED ENV{MYSQL_ROOT})
        set(MYSQL_ROOT "$ENV{MYSQL_ROOT}")
    else()
        foreach(candidate
                "C:/Program Files/MySQL/MySQL Server 8.4"
                "C:/Program Files/MySQL/MySQL Server 8.0"
                "C:/Program Files/MySQL/MySQL Server 9.0"
                "C:/Program Files/Ampps/mysql"
                "C:/xampp/mysql")
            if(EXISTS "${candidate}/include/mysql.h")
                set(MYSQL_ROOT "${candidate}")
                break()
            endif()
        endforeach()
    endif()
endif()

find_path(MYSQL_INCLUDE_DIR mysql.h HINTS "${MYSQL_ROOT}/include" /usr/include/mysql /usr/local/include/mysql)
find_library(MYSQL_LIBRARY NAMES libmysql mysqlclient HINTS "${MYSQL_ROOT}/lib")

if(NOT MYSQL_INCLUDE_DIR OR NOT MYSQL_LIBRARY)
    message(FATAL_ERROR
        "MySQL client library not found. Install MySQL Server (with 'Development components') "
        "and pass -DMYSQL_ROOT=<path>, e.g. \"C:/Program Files/MySQL/MySQL Server 8.0\".")
endif()
message(STATUS "MySQL include: ${MYSQL_INCLUDE_DIR}")
message(STATUS "MySQL library: ${MYSQL_LIBRARY}")

# ---------------------------------------------------------------------------
# Application
# ---------------------------------------------------------------------------
file(GLOB_RECURSE UARMS_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE UARMS_HEADERS CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.h")

add_executable(uarms ${UARMS_SOURCES} ${UARMS_HEADERS})
target_include_directories(uarms PRIVATE "${CMAKE_SOURCE_DIR}/src" "${MYSQL_INCLUDE_DIR}")
target_link_libraries(uarms PRIVATE "${MYSQL_LIBRARY}")

if(MSVC)
    target_compile_options(uarms PRIVATE /W4 /permissive- /utf-8)
    target_compile_definitions(uarms PRIVATE _CRT_SECURE_NO_WARNINGS NOMINMAX)
    set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT uarms)
else()
    target_compile_options(uarms PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Run from the repo root so config/db.ini is found when launched from the IDE.
set_target_properties(uarms PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")

# Copy libmysql.dll next to the .exe on Windows so it runs without PATH changes.
if(WIN32 AND EXISTS "${MYSQL_ROOT}/lib/libmysql.dll")
    add_custom_command(TARGET uarms POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${MYSQL_ROOT}/lib/libmysql.dll" "$<TARGET_FILE_DIR:uarms>")
    foreach(dll libssl-3-x64.dll libcrypto-3-x64.dll)
        if(EXISTS "${MYSQL_ROOT}/bin/${dll}")
            add_custom_command(TARGET uarms POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different "${MYSQL_ROOT}/bin/${dll}" "$<TARGET_FILE_DIR:uarms>")
        endif()
    endforeach()
endif()
