# Find the CEF binary distribution root directory.
set(_CEF_ROOT "")
if(CEF_ROOT AND IS_DIRECTORY "${CEF_ROOT}")
  set(_CEF_ROOT "${CEF_ROOT}")
  set(_CEF_ROOT_EXPLICIT 1)
else()
  set(_ENV_CEF_ROOT "")
  if(DEFINED ENV{CEF_ROOT})
    file(TO_CMAKE_PATH "$ENV{CEF_ROOT}" _ENV_CEF_ROOT)
  endif()
  if(_ENV_CEF_ROOT AND IS_DIRECTORY "${_ENV_CEF_ROOT}")
    set(_CEF_ROOT "${_ENV_CEF_ROOT}")
    set(_CEF_ROOT_EXPLICIT 1)
  endif()
  unset(_ENV_CEF_ROOT)
endif()

if(NOT DEFINED _CEF_ROOT_EXPLICIT)
  message(FATAL_ERROR "Must specify a CEF_ROOT value via CMake or environment variable.")
endif()

if(NOT IS_DIRECTORY "${_CEF_ROOT}/cmake")
  message(FATAL_ERROR "No CMake bootstrap found for CEF binary distribution at: ${CEF_ROOT}.")
endif()

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${_CEF_ROOT}/cmake")
include("cef_variables")
include("cef_macros")

# pkgsrc: generate the CEF version headers that the binary distribution
# normally ships but which are not installed by the libcef package.  All
# values come from -D variables passed by the pkgsrc Makefile, so no version
# is hardcoded here.
if(OS_NETBSD AND DEFINED CEF_VERSION_MAJOR)
  set(_CEF_HDR_DIR "${_CEF_ROOT}/include")
  file(MAKE_DIRECTORY "${_CEF_HDR_DIR}/base/internal")

  file(WRITE "${_CEF_HDR_DIR}/cef_config.h"
"#ifndef CEF_INCLUDE_CEF_CONFIG_H_
#define CEF_INCLUDE_CEF_CONFIG_H_

#define CEF_VERSION ${CEF_VERSION_MAJOR}${CEF_VERSION_PATCH}
#define CEF_VERSION_EXTRA \"\"

#define CEF_USE_X11 1

#endif  // CEF_INCLUDE_CEF_CONFIG_H_
")

  file(WRITE "${_CEF_HDR_DIR}/cef_version.h"
"#ifndef CEF_INCLUDE_CEF_VERSION_H_
#define CEF_INCLUDE_CEF_VERSION_H_

#define CEF_VERSION_MAJOR ${CEF_VERSION_MAJOR}
#define CEF_VERSION_MINOR ${CEF_VERSION_MINOR}
#define CEF_VERSION_PATCH ${CEF_VERSION_PATCH}

#define CEF_COMMIT_NUMBER ${COMMIT_NUMBER}
#define CEF_COMMIT_HASH \"${COMMIT_HASH}\"

#define CHROME_VERSION_MAJOR ${CHROME_VERSION_MAJOR}
#define CHROME_VERSION_MINOR ${CHROME_VERSION_MINOR}
#define CHROME_VERSION_BUILD ${CHROME_VERSION_BUILD}
#define CHROME_VERSION_PATCH ${CHROME_VERSION_PATCH}

// Windows-only sandbox compatibility hash (empty on other platforms).
#define CEF_SANDBOX_COMPAT_HASH \"\"

#endif  // CEF_INCLUDE_CEF_VERSION_H_
")

  file(WRITE "${_CEF_HDR_DIR}/cef_api_versions.h"
"#ifndef CEF_INCLUDE_CEF_API_VERSIONS_H_
#define CEF_INCLUDE_CEF_API_VERSIONS_H_

#include \"include/base/cef_build.h\"

#define CEF_API_VERSION_${CEF_VERSION_MAJOR}00 ${CEF_VERSION_MAJOR}00
#if defined(OS_WIN)
#define CEF_API_HASH_${CEF_VERSION_MAJOR}00 \"\"
#elif defined(OS_MAC)
#define CEF_API_HASH_${CEF_VERSION_MAJOR}00 \"\"
#elif defined(OS_LINUX) || defined(OS_NETBSD)
#define CEF_API_HASH_${CEF_VERSION_MAJOR}00 \"${CEF_API_HASH}\"
#endif

// Oldest supported CEF version.
#define CEF_API_VERSION_MIN CEF_API_VERSION_${CEF_VERSION_MAJOR}00

// Newest supported CEF version.
#define CEF_API_VERSION_LAST CEF_API_VERSION_${CEF_VERSION_MAJOR}00

#endif  // CEF_INCLUDE_CEF_API_VERSIONS_H_
")
endif()
