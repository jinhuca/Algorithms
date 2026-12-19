# sa::core — header-only generic sort algorithms & data structures (C++20).
cmake_minimum_required(VERSION 3.21)

add_library(sa_core INTERFACE)
add_library(sa::core ALIAS sa_core)

target_include_directories(sa_core INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(sa_core INTERFACE cxx_std_20)

# The headers under include/sa are GENERATED from the C++20 module sources under
# core/modules (the .ixx, built by sort_algo.slnx) via scripts/gen_sa_hpp.py --
# the .ixx are the source of truth. Keep the twins in sync: on every build, regenerate
# any .hpp that is stale relative to its .ixx (unchanged twins keep their mtime), so the
# build never stops on drift; the core library depends on this so it runs before any
# consumer. This runs in both the top-level build and the app's standalone
# add_subdirectory(../core), so every consumer is covered. Skipped (with a notice) when
# no Python is available.
find_package(Python3 COMPONENTS Interpreter QUIET)
# find_package only confirms *a* python3 was found on PATH — it does not verify it
# runs. On Windows the "App execution alias" stub (…/WindowsApps/python3.exe)
# satisfies the lookup but is not a real interpreter: it prints a Microsoft Store
# notice and exits nonzero. Probe the resolved interpreter and only register the
# check if it actually runs.
set(_sa_python_ok FALSE)
if (Python3_FOUND)
    execute_process(
        COMMAND "${Python3_EXECUTABLE}" -I -c "pass"
        RESULT_VARIABLE _sa_py_rc OUTPUT_QUIET ERROR_QUIET)
    if (_sa_py_rc EQUAL 0)
        set(_sa_python_ok TRUE)
    endif()
endif()
if (_sa_python_ok)
    add_custom_target(sa_header_sync ALL
        COMMAND ${Python3_EXECUTABLE} -I
                "${CMAKE_CURRENT_SOURCE_DIR}/../../scripts/gen_hpp.py"
                --project "${CMAKE_CURRENT_SOURCE_DIR}/.." --ns sa
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.."
        COMMENT "Syncing core/include/sa/*.hpp from their .ixx (regenerating any stale twin)"
        VERBATIM)
    add_dependencies(sa_core sa_header_sync)
else()
    message(STATUS "No working Python3 interpreter; skipping the sa .hpp<->.ixx auto-sync")
endif()

if (BUILD_TESTING)
    add_subdirectory(tests)
endif()
