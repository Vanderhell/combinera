cmake_minimum_required(VERSION 3.20)
project(Combinera VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(CheckCSourceCompiles)

option(COMBINERA_BUILD_TESTS "Build Combinera tests" OFF)
option(COMBINERA_STRICT_WARNINGS "Enable strict warnings on Combinera targets" ON)
option(COMBINERA_BUILD_EXTENDED_TESTS "Enable extended API tests" OFF)
option(COMBINERA_BUILD_EXTENDED_SOURCE_CHECKS "Compile extended test sources" OFF)
check_c_source_compiles("int main(void) { __extension__ typedef unsigned __int128 combinera_u128; return (int)(combinera_u128)1; }" COMBINERA_HAS_INT128)
if(COMBINERA_HAS_INT128)
  set(_combinera_int128_default ON)
else()
  set(_combinera_int128_default OFF)
endif()
option(COMBINERA_BUILD_INT128_REFERENCE_TESTS "Enable wide-integer oracle tests when supported" ${_combinera_int128_default})

set(COMBINERA_SOURCES
    src/cantor_pair_u32.c
    src/cantor_unpair_u32.c
    src/combination_prev_u32.c
    src/composition_count_u32.c
    src/composition_rank_u32.c
    src/composition_unrank_u32.c
    src/cycle_decompose_small_u32.c
    src/cycle_walk_u32.c
    src/derangement_count_u32.c
    src/hexagonal_number_u32.c
    src/lcg_step_u32.c
    src/lfsr24_step.c
    src/lfsr64_step.c
    src/lfsr8_step.c
    src/lfsr_jump_u32.c
    src/lfsr_reverse_step_u32.c
    src/partition_count_small_u32.c
    src/pentagonal_number_u32.c
    src/permutation_apply_u32.c
    src/permutation_compose_u32.c
    src/permutation_inverse_u32.c
    src/permute_affine_u32.c
    src/permute_feistel16.c
    src/permute_feistel32.c
    src/szudzik_pair_u32.c)

add_library(combinera STATIC ${COMBINERA_SOURCES})
add_library(Combinera::Combinera ALIAS combinera)
set_target_properties(combinera PROPERTIES
    EXPORT_NAME Combinera
    C_STANDARD 99
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS NO)
target_compile_features(combinera PUBLIC c_std_99)
target_include_directories(combinera PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
if(COMBINERA_STRICT_WARNINGS)
  if(MSVC)
    target_compile_options(combinera PRIVATE /W4 /WX)
  else()
    target_compile_options(combinera PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endif()
endif()

install(TARGETS combinera EXPORT CombineraTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/combinera/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/combinera)
install(EXPORT CombineraTargets FILE CombineraTargets.cmake NAMESPACE Combinera::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Combinera)
configure_package_config_file(cmake/CombineraConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/CombineraConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Combinera)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/CombineraConfigVersion.cmake
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/CombineraConfig.cmake
              ${CMAKE_CURRENT_BINARY_DIR}/CombineraConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Combinera)

if(COMBINERA_BUILD_TESTS)
  enable_testing()
  file(GLOB COMBINERA_PUBLIC_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/combinera/*.h")
  foreach(public_header IN LISTS COMBINERA_PUBLIC_HEADERS)
    get_filename_component(header_name "${public_header}" NAME)
    get_filename_component(header_stem "${public_header}" NAME_WE)
    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated")
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/generated/header_${header_stem}.c"
        "#include <combinera/${header_name}>\nint main(void) { return 0; }\n")
    add_executable("combinera_header_${header_stem}" "${CMAKE_CURRENT_BINARY_DIR}/generated/header_${header_stem}.c")
    target_link_libraries("combinera_header_${header_stem}" PRIVATE Combinera::Combinera)
    target_compile_features("combinera_header_${header_stem}" PRIVATE c_std_99)
    if(COMBINERA_STRICT_WARNINGS)
      if(MSVC)
        target_compile_options("combinera_header_${header_stem}" PRIVATE /W4 /WX)
      else()
        target_compile_options("combinera_header_${header_stem}" PRIVATE -Wall -Wextra -Wpedantic -Werror)
      endif()
    endif()
    add_test(NAME "Combinera_header_${header_stem}" COMMAND "combinera_header_${header_stem}")
  endforeach()

  include(CheckLanguage)
  check_language(CXX)
  if(CMAKE_CXX_COMPILER)
    enable_language(CXX)
    file(GLOB COMBINERA_CXX_HEADER_LIST CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/combinera/*.h")
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "")
    foreach(public_header IN LISTS COMBINERA_CXX_HEADER_LIST)
      get_filename_component(header_name "${public_header}" NAME)
      file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "#include <combinera/${header_name}>\n")
    endforeach()
    file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "int main() { return 0; }\n")
    add_executable(combinera_cpp_headers "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp")
    target_link_libraries(combinera_cpp_headers PRIVATE Combinera::Combinera)
    set_target_properties(combinera_cpp_headers PROPERTIES CXX_STANDARD 98 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_test(NAME Combinera_cpp_public_headers COMMAND combinera_cpp_headers)
  endif()

  file(GLOB COMBINERA_TESTS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.c")
  foreach(test_source IN LISTS COMBINERA_TESTS)
    file(READ "${test_source}" test_contents)
    if(test_contents MATCHES "__int128|__uint128_t" AND NOT COMBINERA_BUILD_INT128_REFERENCE_TESTS)
      continue()
    endif()
    get_filename_component(test_stem "${test_source}" NAME_WE)
    add_executable("combinera_test_${test_stem}" "${test_source}")
    target_link_libraries("combinera_test_${test_stem}" PRIVATE Combinera::Combinera)
    target_compile_features("combinera_test_${test_stem}" PRIVATE c_std_99)
    if(COMBINERA_STRICT_WARNINGS)
      if(MSVC)
        target_compile_options("combinera_test_${test_stem}" PRIVATE /W4 /WX /UNDEBUG)
      else()
        target_compile_options("combinera_test_${test_stem}" PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
        if(test_contents MATCHES "__int128|__uint128_t")
          target_compile_options("combinera_test_${test_stem}" PRIVATE -Wno-pedantic)
        endif()
      endif()
    endif()
    add_test(NAME "Combinera_unit_${test_stem}" COMMAND "combinera_test_${test_stem}")
  endforeach()

  if(COMBINERA_BUILD_EXTENDED_TESTS)
    file(GLOB_RECURSE COMBINERA_EXTENDED_TESTS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules/*/tests/*.c")
    foreach(test_source IN LISTS COMBINERA_EXTENDED_TESTS)
      file(READ "${test_source}" test_contents)
      if(test_contents MATCHES "__int128|__uint128_t" AND NOT COMBINERA_BUILD_INT128_REFERENCE_TESTS)
        continue()
      endif()
      file(RELATIVE_PATH rel_test "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules" "${test_source}")
      string(REGEX REPLACE "[^A-Za-z0-9_]" "_" test_stem "${rel_test}")
      string(SHA1 test_hash "${rel_test}")
      string(SUBSTRING "${test_hash}" 0 12 test_hash)
      set(snapshot_dir "${CMAKE_CURRENT_BINARY_DIR}/extended_test_sources/${test_hash}")
      file(MAKE_DIRECTORY "${snapshot_dir}")
      string(PREPEND test_contents "#include <stddef.h>\n")
      string(REGEX REPLACE "(#include[ \t]*[<\"])([^>\"\n]*/)*pc_([A-Za-z0-9_]+)\\.h[>\"]" "#include <combinera/\\3.h>" test_contents "${test_contents}")
      string(REPLACE "pc_" "combinera_" test_contents "${test_contents}")
      file(WRITE "${snapshot_dir}/${test_stem}.c" "${test_contents}")
      add_executable("combinera_extended_${test_stem}" "${snapshot_dir}/${test_stem}.c")
      target_link_libraries("combinera_extended_${test_stem}" PRIVATE Combinera::Combinera)
      target_include_directories("combinera_extended_${test_stem}" PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
      target_compile_features("combinera_extended_${test_stem}" PRIVATE c_std_99)
      if(COMBINERA_STRICT_WARNINGS)
        if(MSVC)
          target_compile_options("combinera_extended_${test_stem}" PRIVATE /W4 /WX /UNDEBUG)
        else()
          target_compile_options("combinera_extended_${test_stem}" PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
          if(test_contents MATCHES "__int128|__uint128_t")
            target_compile_options("combinera_extended_${test_stem}" PRIVATE -Wno-pedantic)
          endif()
        endif()
      endif()
      add_test(NAME "Combinera.extended.${test_stem}" COMMAND "combinera_extended_${test_stem}")
    endforeach()
  endif()
endif()

if(COMBINERA_BUILD_EXTENDED_SOURCE_CHECKS)
  file(GLOB_RECURSE COMBINERA_MODULE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules/*/src/*.c")
  file(GLOB COMBINERA_MODULE_INCLUDE_DIRS CONFIGURE_DEPENDS LIST_DIRECTORIES true
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules/*/include")
  if(COMBINERA_MODULE_SOURCES)
    add_library(combinera_extended_sources OBJECT EXCLUDE_FROM_ALL ${COMBINERA_MODULE_SOURCES})
    target_include_directories(combinera_extended_sources PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        ${COMBINERA_MODULE_INCLUDE_DIRS}
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat"
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat/roundmath")
    target_compile_features(combinera_extended_sources PRIVATE c_std_99)
    if(COMBINERA_STRICT_WARNINGS)
      if(MSVC)
        target_compile_options(combinera_extended_sources PRIVATE /W4 /WX)
      else()
        target_compile_options(combinera_extended_sources PRIVATE -Wall -Wextra -Wpedantic -Werror)
      endif()
    endif()
  endif()
endif()
