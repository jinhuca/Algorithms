cmake_minimum_required(VERSION 3.21)

# Numerics core — header-only generic C++20 algorithms, built into one MSVC library
# (core/modules/numerics.vcxproj). Modules live under core/modules/<topic>/*.ixx; their
# header-only twins under core/include/nu/<topic>/*.hpp are regenerated from the .ixx by the
# unified generator (scripts/gen_hpp.py, see the monorepo README). Current modules:
#   modules/number_theory/number_theory.ixx -> gcd, lcm, egcd, mod_pow, mod_inverse
#   modules/primes/primes.ixx               -> is_prime, sieve, factorize
#   modules/numerical/numerical.ixx         -> bisection, newton, trapezoid, simpson
add_library(nu_core INTERFACE)
add_library(nu::core ALIAS nu_core)
target_include_directories(nu_core INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(nu_core INTERFACE cxx_std_20)

# Keep the .hpp twins in sync with their .ixx: on every build, regenerate any stale twin via
# the unified monorepo generator (../../scripts/gen_hpp.py) so the build never stops on drift.
# Unchanged twins keep their mtime (no needless recompiles). The core library depends on this,
# so regeneration runs before anything that includes the twins. Skipped (with a notice) when no
# working Python3 is available. Mirrors the sa / se / ga cores.
find_package(Python3 COMPONENTS Interpreter QUIET)
set(_nu_python_ok FALSE)
if (Python3_FOUND)
    execute_process(COMMAND "${Python3_EXECUTABLE}" -I -c "pass"
        RESULT_VARIABLE _nu_py_rc OUTPUT_QUIET ERROR_QUIET)
    if (_nu_py_rc EQUAL 0)
        set(_nu_python_ok TRUE)
    endif()
endif()
if (_nu_python_ok)
    add_custom_target(nu_header_sync ALL
        COMMAND ${Python3_EXECUTABLE} -I
                "${CMAKE_CURRENT_SOURCE_DIR}/../../scripts/gen_hpp.py"
                --project "${CMAKE_CURRENT_SOURCE_DIR}/.." --ns nu
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.."
        COMMENT "Syncing numerics_algo/core/include/nu/*.hpp from their .ixx (regenerating any stale twin)"
        VERBATIM)
    add_dependencies(nu_core nu_header_sync)
else()
    message(STATUS "No working Python3 interpreter; skipping the nu .hpp<->.ixx auto-sync")
endif()
