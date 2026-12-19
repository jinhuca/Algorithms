cmake_minimum_required(VERSION 3.21)

# Foundation core — header-only generic C++20 algorithms. Modules live under
# core/modules/**/*.ixx (the single source of truth, built by MSVC); their header-only
# twins under core/include/fo/**/*.hpp are regenerated from the .ixx by the unified
# generator (scripts/gen_hpp.py, see the monorepo README). All the .ixx build into one
# MSVC library (modules/foundation.set.vcxproj). Current modules:
#   modules/set/set.ixx          -> algorithms::foundation::set<T> + set_less (finite set + algebra)
#   modules/set_laws/set_laws.ixx -> algorithms::foundation::laws  (algebra-of-sets law predicates)
#   modules/product/product.ixx  -> cartesian_product  (A × B as a set of pairs)
#   modules/powerset/powerset.ixx -> power_set  (2^A as a set-of-sets)
#   modules/relation/relation.ixx -> relation  (binary relations + properties, closures)
#   modules/function/function.ixx -> function  (functions: single-valued relations)
#   modules/order/order.ixx      -> order theory  (partial-order structure on a carrier)
#   modules/cardinality/cardinality.ixx -> finite counting laws (|A∪B|, |A×B|, |2^A|, equinumerous)
add_library(fo_core INTERFACE)
add_library(fo::core ALIAS fo_core)
target_include_directories(fo_core INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(fo_core INTERFACE cxx_std_20)

# Keep the .hpp twins in sync with their .ixx: on every build, regenerate any stale twin via
# the unified monorepo generator (../../scripts/gen_hpp.py) so the build never stops on drift.
# Unchanged twins keep their mtime (no needless recompiles). The core library depends on this,
# so regeneration runs before anything that includes the twins. Skipped (with a notice) when no
# working Python3 is available. Mirrors the sa / se / ga cores.
find_package(Python3 COMPONENTS Interpreter QUIET)
set(_fo_python_ok FALSE)
if (Python3_FOUND)
    execute_process(COMMAND "${Python3_EXECUTABLE}" -I -c "pass"
        RESULT_VARIABLE _fo_py_rc OUTPUT_QUIET ERROR_QUIET)
    if (_fo_py_rc EQUAL 0)
        set(_fo_python_ok TRUE)
    endif()
endif()
if (_fo_python_ok)
    add_custom_target(fo_header_sync ALL
        COMMAND ${Python3_EXECUTABLE} -I
                "${CMAKE_CURRENT_SOURCE_DIR}/../../scripts/gen_hpp.py"
                --project "${CMAKE_CURRENT_SOURCE_DIR}/.." --ns fo
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.."
        COMMENT "Syncing foundation_algo/core/include/fo/*.hpp from their .ixx (regenerating any stale twin)"
        VERBATIM)
    add_dependencies(fo_core fo_header_sync)
else()
    message(STATUS "No working Python3 interpreter; skipping the fo .hpp<->.ixx auto-sync")
endif()
