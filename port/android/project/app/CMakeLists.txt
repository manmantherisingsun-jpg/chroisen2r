# libmain.so = the matched source (objects compiled by tools/src/port-android.ts with the NDK clang and the
# port's object edits) + the port host (port/host: fake JavaVM/JNIEnv, APK reader, text, SDL2 backend) +
# the Android glue (port/android/jni). SDL2 and FreeType build from the pinned sources in out/android-toolchain.
cmake_minimum_required(VERSION 3.22.1)
project(chroisen2_exact C ASM)
set_property(GLOBAL PROPERTY JOB_POOLS c2r_native=2)
set(CMAKE_JOB_POOL_COMPILE c2r_native)
set(CMAKE_JOB_POOL_LINK c2r_native)
include("${CMAKE_CURRENT_LIST_DIR}/../generated/sources.cmake")
add_compile_options(-O2)
set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
add_subdirectory("${SDL_SOURCE}" "${CMAKE_BINARY_DIR}/sdl")
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(FT_DISABLE_ZLIB ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BZIP2 ON CACHE BOOL "" FORCE)
set(FT_DISABLE_PNG ON CACHE BOOL "" FORCE)
set(FT_DISABLE_HARFBUZZ ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BROTLI ON CACHE BOOL "" FORCE)
add_subdirectory("${FREETYPE_SOURCE}" "${CMAKE_BINARY_DIR}/freetype")
add_library(iconv STATIC IMPORTED)
set_target_properties(iconv PROPERTIES
    IMPORTED_LOCATION "${ICONV_PREFIX}/lib/libiconv.a"
    INTERFACE_INCLUDE_DIRECTORIES "${ICONV_PREFIX}/include")

set(HOST "${C2R_HOST}")
# Every port host file except the Linux runtime stand-ins (liblog and the EABI division helpers come from
# the NDK and android-main.c) and the SDL3 backend.
file(GLOB HOST_SOURCES CONFIGURE_DEPENDS "${HOST}/*.c")
list(REMOVE_ITEM HOST_SOURCES "${HOST}/android-runtime.c" "${HOST}/backend-sdl3.c")
file(GLOB MOD_SOURCES CONFIGURE_DEPENDS "${C2R_ROOT}/port/mods/*.c" "${C2R_ROOT}/port/lua/*.c")
list(REMOVE_ITEM MOD_SOURCES "${C2R_ROOT}/port/lua/linit.c")
list(REMOVE_ITEM MOD_SOURCES "${C2R_ROOT}/port/lua/loadlib.c")
list(REMOVE_ITEM MOD_SOURCES "${C2R_ROOT}/port/lua/liolib.c")
list(REMOVE_ITEM MOD_SOURCES "${C2R_ROOT}/port/lua/loslib.c")
list(REMOVE_ITEM MOD_SOURCES "${C2R_ROOT}/port/lua/ldblib.c")
list(APPEND MOD_SOURCES ${BUILTIN_SOURCES})
# Share the option converter, profile lock and title deletion backup. Drop unused desktop entry points.
# plus the desktop's game-styled in-game menu (Mods, Controls, News, Recovery, Saves) and its mods.dat and
# save-slot helpers; android-menu.c supplies its Android entry points.
set(PROFILE_SOURCES "${C2R_ROOT}/port/app/app-migrate.c" "${C2R_ROOT}/port/app/app-zip.c"
    "${C2R_ROOT}/port/app/app-overlay.c" "${C2R_ROOT}/port/app/app-native.c" "${C2R_ROOT}/port/app/app-saves.c"
    "${C2R_ROOT}/port/app/app-mods.c" "${C2R_ROOT}/port/app/app-archive.c" "${C2R_ROOT}/port/launcher/sha256.c"
    "${C2R_ROOT}/port/launcher/launcher-main.c" "${C2R_ROOT}/port/launcher/import.c")
set_source_files_properties(${PROFILE_SOURCES} PROPERTIES COMPILE_OPTIONS
    "-std=gnu11;-ffunction-sections;-fvisibility=hidden;-Wno-unknown-pragmas")
add_library(main SHARED ${HOST_SOURCES} ${MOD_SOURCES} ${PROFILE_SOURCES}
    "${C2R_ROOT}/port/android/jni/android-menu.c"
    "${C2R_ROOT}/port/recovered/text-paint.c" "${C2R_ROOT}/port/recovered/text-style.c" "${C2R_ROOT}/port/recovered/text-width.c"
    "${C2R_ROOT}/port/android/jni/android-main.c"
    "${MATCHED_WIDEN}" ${MATCHED_OBJECTS})
set_source_files_properties(${MATCHED_OBJECTS} PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
# main.c's main() is the host entry; android-main.c's SDL_main calls it with the app's paths. Its port_back()
# is wrapped by android-main.c (the original's quit question when the game does not use Back).
set_source_files_properties("${HOST}/main.c" PROPERTIES COMPILE_DEFINITIONS "main=C2R_port_main;port_back=C2R_port_back_host")
# Only the interactive SDL2 backend pumps the Android menu. Virtual-clock scripts bypass it.
set_source_files_properties("${HOST}/backend-sdl.c" PROPERTIES COMPILE_DEFINITIONS "SDL_PollEvent=C2R_AndroidPollEvent")
# C2R_ENTITY_GUARD: retail's zeroed memory before gEntity (port/host/layout.c).
target_compile_definitions(main PRIVATE C2R_HOST_SDL=2 _GNU_SOURCE=1 C2R_ENTITY_GUARD=1)
target_include_directories(main PRIVATE "${C2R_ROOT}/port/android/compat" "${HOST}" "${C2R_ROOT}/port/recovered"
    "${C2R_GENERATED}/include" "${C2R_ROOT}/third_party/lua/src" "${C2R_ROOT}/port/launcher" "${C2R_ROOT}/port/app")
set_source_files_properties(${HOST_SOURCES} ${MOD_SOURCES} "${C2R_ROOT}/port/android/jni/android-main.c"
    PROPERTIES COMPILE_OPTIONS "-std=gnu11;-include;${HOST}/shim.h;-Wall;-Wno-unused-parameter")
target_link_libraries(main PRIVATE SDL2 freetype iconv z m log)
# -Bsymbolic: the game's calls bind to this library's definitions (the host's time()/clock(), the
# interposed getDocumentFolder), never to the zygote's libc first.
target_link_options(main PRIVATE "-Wl,-Bsymbolic" "-Wl,-z,max-page-size=16384" "-Wl,--gc-sections"
    "-Wl,--wrap=MC_grpCreateOffScreenFrameBuffer")
