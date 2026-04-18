# Install script for directory: /data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/data/data/com.termux/files/usr/opt/emscripten/cache/sysroot")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Debug")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "TRUE")
endif()

# Set path to fallback-tool for dependency-resolution.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/data/data/com.termux/files/usr/bin/llvm-objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/harfbuzz" TYPE FILE FILES
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-aat-layout.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-aat.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-blob.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-buffer.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-common.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-cplusplus.hh"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-deprecated.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-draw.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-face.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-font.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-map.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-ot-color.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-ot-deprecated.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-ot-font.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-ot-layout.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-ot-math.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-ot-meta.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-ot-metrics.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-ot-name.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-ot-shape.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-ot-var.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-ot.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-paint.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-set.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-shape-plan.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-shape.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-style.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-unicode.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-version.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-ft.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/external/harfbuzz/src/hb-subset.h"
    )
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/data/data/com.termux/files/home/projects/geomancy/SDL3_ttf/build-emscripten/external/harfbuzz/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
