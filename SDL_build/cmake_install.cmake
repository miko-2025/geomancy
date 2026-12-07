# Install script for directory: /data/data/com.termux/files/home/projects/geomancy/SDL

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
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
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
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/pkgconfig" TYPE FILE FILES "/data/data/com.termux/files/home/projects/geomancy/SDL/build-emscripten/sdl3.pc")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE STATIC_LIBRARY FILES "/data/data/com.termux/files/home/projects/geomancy/SDL/build-emscripten/libSDL3.a")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL3/SDL3headersTargets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL3/SDL3headersTargets.cmake"
         "/data/data/com.termux/files/home/projects/geomancy/SDL/build-emscripten/CMakeFiles/Export/35815d1d52a6ea1175d74784b559bdb6/SDL3headersTargets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL3/SDL3headersTargets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL3/SDL3headersTargets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL3" TYPE FILE FILES "/data/data/com.termux/files/home/projects/geomancy/SDL/build-emscripten/CMakeFiles/Export/35815d1d52a6ea1175d74784b559bdb6/SDL3headersTargets.cmake")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL3/SDL3staticTargets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL3/SDL3staticTargets.cmake"
         "/data/data/com.termux/files/home/projects/geomancy/SDL/build-emscripten/CMakeFiles/Export/35815d1d52a6ea1175d74784b559bdb6/SDL3staticTargets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL3/SDL3staticTargets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL3/SDL3staticTargets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL3" TYPE FILE FILES "/data/data/com.termux/files/home/projects/geomancy/SDL/build-emscripten/CMakeFiles/Export/35815d1d52a6ea1175d74784b559bdb6/SDL3staticTargets.cmake")
  if(CMAKE_INSTALL_CONFIG_NAME MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
    file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL3" TYPE FILE FILES "/data/data/com.termux/files/home/projects/geomancy/SDL/build-emscripten/CMakeFiles/Export/35815d1d52a6ea1175d74784b559bdb6/SDL3staticTargets-release.cmake")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/SDL3" TYPE FILE FILES
    "/data/data/com.termux/files/home/projects/geomancy/SDL/build-emscripten/SDL3Config.cmake"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/build-emscripten/SDL3ConfigVersion.cmake"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/SDL3" TYPE FILE FILES
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_assert.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_asyncio.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_atomic.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_audio.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_begin_code.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_bits.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_blendmode.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_camera.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_clipboard.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_close_code.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_copying.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_cpuinfo.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_dialog.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_dlopennote.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_egl.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_endian.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_error.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_events.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_filesystem.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_gamepad.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_gpu.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_guid.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_haptic.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_hidapi.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_hints.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_init.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_intrin.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_iostream.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_joystick.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_keyboard.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_keycode.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_loadso.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_locale.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_log.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_main.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_main_impl.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_messagebox.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_metal.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_misc.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_mouse.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_mutex.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_oldnames.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_opengl.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_opengl_glext.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_opengles.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_opengles2.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_opengles2_gl2.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_opengles2_gl2ext.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_opengles2_gl2platform.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_opengles2_khrplatform.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_openxr.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_pen.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_pixels.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_platform.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_platform_defines.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_power.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_process.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_properties.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_rect.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_render.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_scancode.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_sensor.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_stdinc.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_storage.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_surface.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_system.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_thread.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_time.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_timer.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_touch.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_tray.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_version.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_video.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/include/SDL3/SDL_vulkan.h"
    "/data/data/com.termux/files/home/projects/geomancy/SDL/build-emscripten/include-revision/SDL3/SDL_revision.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/licenses/SDL3" TYPE FILE FILES "/data/data/com.termux/files/home/projects/geomancy/SDL/LICENSE.txt")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/data/data/com.termux/files/home/projects/geomancy/SDL/build-emscripten/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
if(CMAKE_INSTALL_COMPONENT)
  if(CMAKE_INSTALL_COMPONENT MATCHES "^[a-zA-Z0-9_.+-]+$")
    set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INSTALL_COMPONENT}.txt")
  else()
    string(MD5 CMAKE_INST_COMP_HASH "${CMAKE_INSTALL_COMPONENT}")
    set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INST_COMP_HASH}.txt")
    unset(CMAKE_INST_COMP_HASH)
  endif()
else()
  set(CMAKE_INSTALL_MANIFEST "install_manifest.txt")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/data/data/com.termux/files/home/projects/geomancy/SDL/build-emscripten/${CMAKE_INSTALL_MANIFEST}"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
