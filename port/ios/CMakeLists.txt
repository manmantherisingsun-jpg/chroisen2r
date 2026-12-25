# the exact-source port for iOS. tools/src/port-ios.ts writes the folder this builds in: the needed sources at
# their repository paths, generated/ (one wrapper per matched unit with the port's symbol edits, and
# sources.cmake), and deps/ with SDL3 and FreeType.
#   cmake -S port/ios -B build -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphonesimulator
cmake_minimum_required(VERSION 3.22)
project(Chroisen2R C OBJC)
get_filename_component(ROOT "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
include("${ROOT}/generated/sources.cmake")

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
add_subdirectory("${ROOT}/deps/SDL3-3.4.22" sdl EXCLUDE_FROM_ALL)
foreach(option FT_DISABLE_BZIP2 FT_DISABLE_PNG FT_DISABLE_HARFBUZZ FT_DISABLE_BROTLI FT_DISABLE_ZLIB)
  set(${option} ON CACHE BOOL "" FORCE)
endforeach()
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
add_subdirectory("${ROOT}/deps/freetype-VER-2-13-3" freetype EXCLUDE_FROM_ALL)

# The game: matched units, each compiled through its generated wrapper.
add_library(matched OBJECT ${MATCHED_SOURCES})
target_compile_options(matched PRIVATE ${MATCHED_FLAGS})
target_compile_options(matched PRIVATE -include "${ROOT}/port/host/shim.h" -idirafter "${ROOT}/generated/include")
target_include_directories(matched PRIVATE "${ROOT}/decomp/module-28/zlib/sys")

file(GLOB_RECURSE MOD_FILES "${ROOT}/mods/builtin/*/mod.txt" "${ROOT}/mods/builtin/*/*.lua")
file(GLOB LICENSES "${ROOT}/generated/licenses/*.txt")
add_executable(Chroisen2R MACOSX_BUNDLE ${HOST_SOURCES} "${ROOT}/port/ios/ios-main.m"
  $<TARGET_OBJECTS:matched> ${MOD_FILES} ${LICENSES} ${ICONS})
foreach(source ${HOST_SOURCES})
  set_source_files_properties("${source}" PROPERTIES COMPILE_DEFINITIONS "${HOST_DEFINES_${source}}")
endforeach()
foreach(file ${MOD_FILES})
  get_filename_component(dir "${file}" DIRECTORY)
  file(RELATIVE_PATH dir "${ROOT}" "${dir}")
  set_source_files_properties("${file}" PROPERTIES MACOSX_PACKAGE_LOCATION "Resources/${dir}" HEADER_FILE_ONLY TRUE)
endforeach()
set_source_files_properties(${ICONS} PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
set_source_files_properties(${LICENSES} PROPERTIES MACOSX_PACKAGE_LOCATION Resources/licenses)
set_source_files_properties("${ROOT}/port/ios/ios-main.m" PROPERTIES COMPILE_OPTIONS "-fobjc-arc")
target_compile_options(Chroisen2R PRIVATE -std=gnu11 -Wall -Wno-unused-parameter
  -include "${ROOT}/port/host/shim.h" -idirafter "${ROOT}/generated/include")
target_compile_definitions(Chroisen2R PRIVATE C2R_HOST_SDL=3 C2R_LAUNCHER=1 C2R_APP_SHELL=1 C2R_TOUCH_HOST=1
  C2R_PHONE=1 _DARWIN_C_SOURCE=1 GLES_SILENCE_DEPRECATION=1)
target_include_directories(Chroisen2R PRIVATE "${ROOT}/port/host" "${ROOT}/port/launcher" "${ROOT}/port/app"
  "${ROOT}/port/recovered" "${ROOT}/third_party/lua/src")
target_link_libraries(Chroisen2R PRIVATE SDL3::SDL3-static freetype iconv z "-framework UIKit"
  "-framework UniformTypeIdentifiers")
# Weak references the port leaves unset when a part is not built. Mach-O needs each name allowed at link time.
foreach(symbol C2R_AndroidCrashReport C2R_AndroidOpenMods C2R_AndroidOpenTitlePage chroisen2r_mod_init_online_services)
  target_link_options(Chroisen2R PRIVATE "LINKER:-U,_${symbol}")
endforeach()
set_target_properties(Chroisen2R PROPERTIES
  MACOSX_BUNDLE_INFO_PLIST "${ROOT}/port/ios/Info.plist"
  XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER io.github.chroisen2r.port
  XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
  XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED NO)
