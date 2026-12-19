cmake_minimum_required(VERSION 3.21)

# Combinatorics core — header-only generic C++20 algorithms, organized by the three classic
# categories of combinatorial algorithms (one MSVC library each). Modules live under
# core/modules/<category>/*.ixx (the single source of truth); their header-only twins under
# core/include/cb/<category>/*.hpp are regenerated from the .ixx by the unified generator
# (scripts/gen_hpp.py, see the monorepo README). Categories:
#   enumeration/ -> count the structures (factorial, P, C, multisets, Catalan, partition
#                   counts p(n)/p(n,k), Stirling S(n,k)/c(n,k), Bell B(n))
#   generation/  -> construct them all (permutation / combination / integer-partition generators)
#   search/      -> find one example if it exists (predicate finders, subset-sum backtracking)
add_library(cb_core INTERFACE)
add_library(cb::core ALIAS cb_core)
target_include_directories(cb_core INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(cb_core INTERFACE cxx_std_20)

# Keep the .hpp twins in sync with their .ixx: on every build, regenerate any stale twin via
# the unified monorepo generator (../../scripts/gen_hpp.py) so the build never stops on drift.
# Unchanged twins keep their mtime (no needless recompiles). The core library depends on this,
# so regeneration runs before anything that includes the twins. Skipped (with a notice) when no
# working Python3 is available. Mirrors the sa / se / ga cores.
find_package(Python3 COMPONENTS Interpreter QUIET)
set(_cb_python_ok FALSE)
if (Python3_FOUND)
    execute_process(COMMAND "${Python3_EXECUTABLE}" -I -c "pass"
        RESULT_VARIABLE _cb_py_rc OUTPUT_QUIET ERROR_QUIET)
    if (_cb_py_rc EQUAL 0)
        set(_cb_python_ok TRUE)
    endif()
endif()
if (_cb_python_ok)
    add_custom_target(cb_header_sync ALL
        COMMAND ${Python3_EXECUTABLE} -I
                "${CMAKE_CURRENT_SOURCE_DIR}/../../scripts/gen_hpp.py"
                --project "${CMAKE_CURRENT_SOURCE_DIR}/.." --ns cb
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.."
        COMMENT "Syncing combinatorics_algo/core/include/cb/*.hpp from their .ixx (regenerating any stale twin)"
        VERBATIM)
    add_dependencies(cb_core cb_header_sync)
else()
    message(STATUS "No working Python3 interpreter; skipping the cb .hpp<->.ixx auto-sync")
endif()
