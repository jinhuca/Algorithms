# ga::core — header-only generic graph algorithms & data structures (C++20).
cmake_minimum_required(VERSION 3.21)

add_library(ga_core INTERFACE)
add_library(ga::core ALIAS ga_core)

target_include_directories(ga_core INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(ga_core INTERFACE cxx_std_20)

# The headers under include/ga are GENERATED from the C++20 module sources under
# core/modules (the .ixx, built by graph_algo.slnx) via scripts/gen_ga_hpp.py --
# the .ixx are the source of truth. Keep the twins in sync: on every build,
# regenerate any .hpp that is stale relative to its .ixx (unchanged twins keep
# their mtime), so the build never stops on drift; the core library depends on
# this so it runs before any consumer. This runs in both the top-level build and
# the visualizer's standalone add_subdirectory(../core), so every consumer is
# covered. Skipped (with a notice) when no Python is available.
find_package(Python3 COMPONENTS Interpreter QUIET)
# find_package only confirms *a* python3 was found on PATH — it does not verify
# it runs. On Windows the "App execution alias" stub
# (…/WindowsApps/python3.exe) satisfies the lookup but is not a real
# interpreter: it prints a Microsoft Store notice and exits nonzero. Wiring the
# ALL target to that stub fails the build (after the exe is already linked, so
# "compilation succeeds" yet the overall build returns 1). Probe the resolved
# interpreter and only register the check if it actually runs.
set(_ga_python_ok FALSE)
if (Python3_FOUND)
    execute_process(
        COMMAND "${Python3_EXECUTABLE}" -I -c "pass"
        RESULT_VARIABLE _ga_py_rc OUTPUT_QUIET ERROR_QUIET)
    if (_ga_py_rc EQUAL 0)
        set(_ga_python_ok TRUE)
    endif()
endif()
if (_ga_python_ok)
    add_custom_target(ga_header_sync ALL
        COMMAND ${Python3_EXECUTABLE} -I
                "${CMAKE_CURRENT_SOURCE_DIR}/../../scripts/gen_hpp.py"
                --project "${CMAKE_CURRENT_SOURCE_DIR}/.." --ns ga
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.."
        COMMENT "Syncing core/include/ga/*.hpp from their .ixx (regenerating any stale twin)"
        VERBATIM)
    add_dependencies(ga_core ga_header_sync)
else()
    message(STATUS "No working Python3 interpreter; skipping the ga .hpp<->.ixx auto-sync")
endif()

if (BUILD_TESTING)
    add_subdirectory(tests)
endif()
