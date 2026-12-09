# pkgsrc-provided Thrift configuration for CMake find_package(Thrift CONFIG)
# Replaces the vcpkg-installed Thrift that JCEF normally uses.
# Uses find_library/find_path so no absolute paths are hardcoded.

if(NOT TARGET thrift::thrift)
  find_library(THRIFT_LIB NAMES thrift REQUIRED)
  find_path(THRIFT_INCLUDE_DIR NAMES thrift/Thrift.h REQUIRED)
  add_library(thrift::thrift IMPORTED UNKNOWN)
  set_target_properties(thrift::thrift PROPERTIES
    IMPORTED_LOCATION "${THRIFT_LIB}"
    INTERFACE_INCLUDE_DIRECTORIES "${THRIFT_INCLUDE_DIR}/.."
  )
endif()

set(Thrift_FOUND TRUE)
set(THRIFT_LIBRARIES "${THRIFT_LIB}")
set(THRIFT_INCLUDE_DIRS "${THRIFT_INCLUDE_DIR}/..")
