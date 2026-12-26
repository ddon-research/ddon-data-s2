# A unit that does not compile must not hide among 2,400 that do: each of its
# errors is shown when it happens, the other units go on, and one list names the
# failed units again, each with its first error, once every unit was read. It
# holds those of src/, library/, samples/ and tests/ alike. The library and the
# programs wait for it, so it is the last thing that a failed build says.
# A failed unit leaves no object, so the next build tries it again.

set(DDON_UNIT_SCRIPT ${CMAKE_CURRENT_LIST_DIR}/unit.cmake)
set(DDON_FAILED_UNITS_SCRIPT ${CMAKE_CURRENT_LIST_DIR}/failed-units.cmake)

# ddon_list_failed_units(<list> [ALL] [OPTIONS <option>...]): the new target
# <list> names the failed units of each object library that is put into it, and
# fails; with ALL every build makes it. OPTIONS go to failed-units.cmake.
function(ddon_list_failed_units list)
  cmake_parse_arguments(PARSE_ARGV 1 arg "ALL" "" "OPTIONS")
  set(all)
  if(arg_ALL)
    set(all ALL)
  endif()
  add_custom_target(${list} ${all}
    COMMAND ${CMAKE_COMMAND} "-DOBJECTS=$<TARGET_PROPERTY:${list},DDON_OBJECTS>" ${arg_OPTIONS}
      -P ${DDON_FAILED_UNITS_SCRIPT}
    COMMENT "Looking for units that do not compile" VERBATIM)
endfunction()

# ddon_name_failed_units(<object library> [IN <list>...]): the library's units
# compile through unit.cmake, and each of the lists, `failed-units` of a build
# and `check-syntax` of a check when none is given, names the failed ones.
function(ddon_name_failed_units target)
  cmake_parse_arguments(PARSE_ARGV 1 arg "" "" "IN")
  if(NOT arg_IN)
    set(arg_IN failed-units check-syntax)
  endif()
  get_target_property(folder ${target} BINARY_DIR)
  set(objects "${folder}/CMakeFiles/${target}.dir")
  foreach(list IN LISTS arg_IN)
    get_target_property(listed ${list} DDON_OBJECTS)
    if(NOT objects IN_LIST listed)
      set_property(TARGET ${list} APPEND PROPERTY DDON_OBJECTS "${objects}")
      add_dependencies(${list} ${target})
    endif()
  endforeach()
  # A launcher of the reader's own (ccache) stays between the two.
  set_target_properties(${target} PROPERTIES CXX_COMPILER_LAUNCHER
    "${CMAKE_COMMAND};-P;${DDON_UNIT_SCRIPT};--;${CMAKE_CXX_COMPILER_LAUNCHER}")
endfunction()
