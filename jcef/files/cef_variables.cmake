# Must be loaded via FindCEF.cmake.
if(NOT DEFINED _CEF_ROOT_EXPLICIT)
  message(FATAL_ERROR "Use find_package(CEF) to load this file.")
endif()


#
# Shared configuration.
#

# Determine the platform.
if("${CMAKE_SYSTEM_NAME}" STREQUAL "Darwin")
  set(OS_MAC 1)
  set(OS_MACOSX 1)
  set(OS_POSIX 1)
elseif("${CMAKE_SYSTEM_NAME}" STREQUAL "Linux")
  set(OS_LINUX 1)
  set(OS_POSIX 1)
elseif("${CMAKE_SYSTEM_NAME}" STREQUAL "NetBSD")
  set(OS_NETBSD 1)
  set(OS_POSIX 1)
elseif("${CMAKE_SYSTEM_NAME}" STREQUAL "Windows")
  set(OS_WINDOWS 1)
endif()

# Determine the project architecture.
if(NOT DEFINED PROJECT_ARCH)
  if(("${CMAKE_HOST_SYSTEM_PROCESSOR}" STREQUAL "arm64") OR
     ("${CMAKE_CXX_COMPILER_ARCHITECTURE_ID}" STREQUAL "ARM64"))
    set(PROJECT_ARCH "arm64")
  elseif(CMAKE_SIZEOF_VOID_P MATCHES 8)
    set(PROJECT_ARCH "x86_64")
  else()
    set(PROJECT_ARCH "x86")
  endif()
endif()

if(${CMAKE_GENERATOR} STREQUAL "Ninja")
  set(GEN_NINJA 1)
elseif(${CMAKE_GENERATOR} STREQUAL "Unix Makefiles")
  set(GEN_MAKEFILES 1)
endif()

# Determine the build type.
if(NOT CMAKE_BUILD_TYPE AND (GEN_NINJA OR GEN_MAKEFILES))
  set(CMAKE_BUILD_TYPE Release)
  message(WARNING "No CMAKE_BUILD_TYPE value selected, using ${CMAKE_BUILD_TYPE}")
endif()


# Path to the include directory.
# pkgsrc: point at _CEF_ROOT (the fake dist root) so that
# #include "include/cef_base.h" resolves via its real include/ dir.
set(CEF_INCLUDE_PATH "${_CEF_ROOT}")

# Path to the libcef_dll_wrapper target.
set(CEF_LIBCEF_DLL_WRAPPER_PATH "${_CEF_ROOT}/libcef_dll")


# Shared compiler/linker flags.
list(APPEND CEF_COMPILER_DEFINES
  __STDC_CONSTANT_MACROS __STDC_FORMAT_MACROS
  )


# Configure use of the sandbox.
option(USE_SANDBOX "Enable or disable use of the sandbox." OFF)


# Optionally configure the CEF API version.
if(DEFINED api_version)
  string(LENGTH "${api_version}" length)
  if (NOT length EQUAL 5 OR NOT api_version MATCHES "^[0-9]+$")
    message(FATAL_ERROR "Expected a 5 digit number for api_version, got '${api_version}'")
  endif()
  list(APPEND CEF_COMPILER_DEFINES
    CEF_API_VERSION=${api_version}
  )
endif()


#
# NetBSD configuration.
#

if(OS_NETBSD)
  set(CEF_LIBTYPE SHARED)
  list(APPEND CEF_COMPILER_FLAGS
    -fno-strict-aliasing
    -fPIC
    -fstack-protector
    -funwind-tables
    -fvisibility=hidden
    -pipe
    -pthread
    -I/usr/X11R7/include
    -Wall
    -Wno-missing-field-initializers
    -Wno-unused-parameter
    -Wno-error=comment
    -Wno-comment
    -Wno-deprecated-declarations
    )
  list(APPEND CEF_C_COMPILER_FLAGS
    -std=c99
    )
  list(APPEND CEF_CXX_COMPILER_FLAGS
    -fno-exceptions
    -fno-rtti
    -fvisibility-inlines-hidden
    -std=c++20
    -Wsign-compare
    )
  list(APPEND CEF_COMPILER_FLAGS_DEBUG
    -O0
    -g
    )
  list(APPEND CEF_COMPILER_FLAGS_RELEASE
    -O2
    -fdata-sections
    -ffunction-sections
    -fno-ident
    )
  list(APPEND CEF_LINKER_FLAGS
    -fPIC
    -pthread
    -Wl,--disable-new-dtags
    -Wl,-z,noexecstack
    -Wl,-z,now
    -Wl,-z,relro
    )
  list(APPEND CEF_LINKER_FLAGS_RELEASE
    -Wl,-O1
    -Wl,--unresolved-symbols=ignore-in-shared-libs
    )
  list(APPEND CEF_COMPILER_DEFINES
    _FILE_OFFSET_BITS=64
    )
  list(APPEND CEF_COMPILER_DEFINES_RELEASE
    NDEBUG
    )

  if(PROJECT_ARCH STREQUAL "x86_64")
    list(APPEND CEF_COMPILER_FLAGS
      -m64
      -march=x86-64
      )
    list(APPEND CEF_LINKER_FLAGS
      -m64
      )
  endif()

  # Standard libraries (all dependencies of libcef.so).
  # Library names only — buildlink provides the -L search paths.
  set(CEF_STANDARD_LIBS
    X11
    Xtst
    xcb
    xkbcommon
    gbm
    atk-1.0
    gobject-2.0
    gio-2.0
    glib-2.0
    fontconfig
    freetype
    harfbuzz
    harfbuzz-subset
    xml2
    xslt
    nspr4
    nss3
    smime3
    ssl3
    aom
    dav1d
    opus
    vpx
    jpeg
    udev
    dbus-1
    cairo
    cups
    z
    pthread
    m
    )

  # libcef.so contains Rust code; link the system Rust std runtime.
  # Path is provided by the pkgsrc Makefile via -DRUST_STD_LIB=...
  if(DEFINED RUST_STD_LIB)
    list(APPEND CEF_STANDARD_LIBS "${RUST_STD_LIB}")
  endif()

  # JAWT (Java-AWT Native Interface) for X11 canvas access.
  find_library(JAWT_LIB
    NAMES jawt
    PATHS ${JAVA_HOME}/lib
    NO_DEFAULT_PATH
    )
  if(JAWT_LIB)
    list(APPEND CEF_STANDARD_LIBS "${JAWT_LIB}")
  endif()

  # CEF directory paths.
  set(CEF_RESOURCE_DIR        "${_CEF_ROOT}/Resources")
  set(CEF_BINARY_DIR          "${_CEF_ROOT}/${CMAKE_BUILD_TYPE}")
  set(CEF_BINARY_DIR_DEBUG    "${_CEF_ROOT}/Debug")
  set(CEF_BINARY_DIR_RELEASE  "${_CEF_ROOT}/Release")

  # CEF library paths.
  set(CEF_LIB_DEBUG   "${CEF_BINARY_DIR_DEBUG}/libcef.so")
  set(CEF_LIB_RELEASE "${CEF_BINARY_DIR_RELEASE}/libcef.so")

  # Separate wrapper shared library (built by the libcef pkgsrc package).
  # Use $ORIGIN-relative path so that the installed binary finds it next to itself.
  set(CEF_WRAPPER_LIB_RELEASE "${_CEF_ROOT}/Release/libcef_dll_wrapper_so.so")

  # List of CEF binary files (empty for pkgsrc build - libcef is external).
  set(CEF_BINARY_FILES)

  # List of CEF resource files.
  set(CEF_RESOURCE_FILES)
endif()


#
# Linux configuration (kept for reference / non-pkgsrc builds).
#

if(OS_LINUX)
  set(CEF_LIBTYPE SHARED)
  list(APPEND CEF_COMPILER_FLAGS
    -fno-strict-aliasing
    -fPIC
    -fstack-protector
    -funwind-tables
    -fvisibility=hidden
    --param=ssp-buffer-size=4
    -pipe
    -pthread
    -Wall
    -Werror
    -Wno-missing-field-initializers
    -Wno-unused-parameter
    -Wno-error=comment
    -Wno-comment
    -Wno-deprecated-declarations
    )
  list(APPEND CEF_C_COMPILER_FLAGS
    -std=c99
    )
  list(APPEND CEF_CXX_COMPILER_FLAGS
    -fno-exceptions
    -fno-rtti
    -fno-threadsafe-statics
    -fvisibility-inlines-hidden
    -std=c++20
    -Wsign-compare
    )
  list(APPEND CEF_COMPILER_FLAGS_DEBUG
    -O0
    -g
    )
  list(APPEND CEF_COMPILER_FLAGS_RELEASE
    -O2
    -fdata-sections
    -ffunction-sections
    -fno-ident
    -U_FORTIFY_SOURCE
    -D_FORTIFY_SOURCE=2
    )
  list(APPEND CEF_LINKER_FLAGS
    -fPIC
    -pthread
    -Wl,--disable-new-dtags
    -Wl,--fatal-warnings
    -Wl,-rpath,.
    -Wl,-z,noexecstack
    -Wl,-z,now
    -Wl,-z,relro
    )
  list(APPEND CEF_LINKER_FLAGS_RELEASE
    -Wl,-O1
    -Wl,--as-needed
    -Wl,--gc-sections
    )
  list(APPEND CEF_COMPILER_DEFINES
    _FILE_OFFSET_BITS=64
    )
  list(APPEND CEF_COMPILER_DEFINES_RELEASE
    NDEBUG
    )

  if(PROJECT_ARCH STREQUAL "x86_64")
    list(APPEND CEF_COMPILER_FLAGS
      -m64
      -march=x86-64
      )
    list(APPEND CEF_LINKER_FLAGS
      -m64
      )
  endif()

  set(CEF_STANDARD_LIBS
    X11
    )

  set(CEF_RESOURCE_DIR        "${_CEF_ROOT}/Resources")
  set(CEF_BINARY_DIR          "${_CEF_ROOT}/${CMAKE_BUILD_TYPE}")
  set(CEF_BINARY_DIR_DEBUG    "${_CEF_ROOT}/Debug")
  set(CEF_BINARY_DIR_RELEASE  "${_CEF_ROOT}/Release")

  set(CEF_LIB_DEBUG   "${CEF_BINARY_DIR_DEBUG}/libcef.so")
  set(CEF_LIB_RELEASE "${CEF_BINARY_DIR_RELEASE}/libcef.so")

  set(CEF_BINARY_FILES
    chrome-sandbox
    libcef.so
    libEGL.so
    libGLESv2.so
    libvk_swiftshader.so
    libvulkan.so.1
    v8_context_snapshot.bin
    vk_swiftshader_icd.json
    )

  set(CEF_RESOURCE_FILES
    chrome_100_percent.pak
    chrome_200_percent.pak
    resources.pak
    icudtl.dat
    locales
    )

  if(USE_SANDBOX)
    list(APPEND CEF_COMPILER_DEFINES
      CEF_USE_SANDBOX
      )
  endif()
endif()


#
# Mac OS X configuration.
#

if(OS_MAC)
  set(CEF_LIBTYPE SHARED)
  set(CEF_RESOURCE_DIR        "${_CEF_ROOT}/Resources")
  set(CEF_BINARY_DIR          "${_CEF_ROOT}/${CMAKE_BUILD_TYPE}")
  set(CEF_BINARY_DIR_DEBUG    "${_CEF_ROOT}/Debug")
  set(CEF_BINARY_DIR_RELEASE  "${_CEF_ROOT}/Release")

  set(CEF_LIB_DEBUG   "${CEF_BINARY_DIR_DEBUG}/libcef.dylib")
  set(CEF_LIB_RELEASE "${CEF_BINARY_DIR_RELEASE}/libcef.dylib")
endif()


#
# Windows configuration.
#

if(OS_WINDOWS)
  set(CEF_LIBTYPE STATIC)
  set(CEF_RESOURCE_DIR        "${_CEF_ROOT}/Resources")
  set(CEF_BINARY_DIR          "${_CEF_ROOT}/${CMAKE_BUILD_TYPE}")
  set(CEF_BINARY_DIR_DEBUG    "${_CEF_ROOT}/Debug")
  set(CEF_BINARY_DIR_RELEASE  "${_CEF_ROOT}/Release")

  set(CEF_LIB_DEBUG   "${CEF_BINARY_DIR_DEBUG}/libcef.lib")
  set(CEF_LIB_RELEASE "${CEF_BINARY_DIR_RELEASE}/libcef.lib")
endif()
