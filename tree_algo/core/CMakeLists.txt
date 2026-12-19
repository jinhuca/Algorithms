cmake_minimum_required(VERSION 3.21)

# Tree core — header-only generic C++20 algorithms, built into one MSVC library
# (core/modules/tree.vcxproj). Modules live under core/modules/<topic>/*.ixx; their header-only
# twins under core/include/tr/<topic>/*.hpp are regenerated from the .ixx by the unified
# generator (scripts/gen_hpp.py, see the monorepo README). Current modules:
#   modules/traversal/traversal.ixx       -> node<T> + pre/in/post/level-order traversals
#   modules/bst/bst.ixx                   -> bst<T> (insert / contains / erase / inorder)
#   modules/heap/heap.ixx                 -> heap<T,Compare> (array-backed binary heap)
#   modules/disjoint_set/disjoint_set.ixx -> dsu (union-find)
#   modules/fenwick/fenwick.ixx           -> fenwick (binary indexed tree)
add_library(tr_core INTERFACE)
add_library(tr::core ALIAS tr_core)
target_include_directories(tr_core INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(tr_core INTERFACE cxx_std_20)

# Keep the .hpp twins in sync with their .ixx: on every build, regenerate any stale twin
# via the unified monorepo generator (../../scripts/gen_hpp.py) so the build never stops on
# drift. Unchanged twins keep their mtime (no needless recompiles). The core library depends
# on this, so regeneration runs before anything that includes the twins. Skipped (with a
# notice) when no working Python3 is available. Mirrors the sa / se / ga cores.
find_package(Python3 COMPONENTS Interpreter QUIET)
set(_tr_python_ok FALSE)
if (Python3_FOUND)
    execute_process(COMMAND "${Python3_EXECUTABLE}" -I -c "pass"
        RESULT_VARIABLE _tr_py_rc OUTPUT_QUIET ERROR_QUIET)
    if (_tr_py_rc EQUAL 0)
        set(_tr_python_ok TRUE)
    endif()
endif()
if (_tr_python_ok)
    add_custom_target(tr_header_sync ALL
        COMMAND ${Python3_EXECUTABLE} -I
                "${CMAKE_CURRENT_SOURCE_DIR}/../../scripts/gen_hpp.py"
                --project "${CMAKE_CURRENT_SOURCE_DIR}/.." --ns tr
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.."
        COMMENT "Syncing tree_algo/core/include/tr/*.hpp from their .ixx (regenerating any stale twin)"
        VERBATIM)
    add_dependencies(tr_core tr_header_sync)
else()
    message(STATUS "No working Python3 interpreter; skipping the tr .hpp<->.ixx auto-sync")
endif()
