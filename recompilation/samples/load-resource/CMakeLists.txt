# The load-resource sample: a program that loads the game's resource files with
# the load/save library (library/). Built on the Linux and Windows hosts; a
# PS4 build has no host to run it on.

add_library(load_resource_objects OBJECT main.cpp)
target_link_libraries(load_resource_objects PRIVATE ddon_resource)
target_compile_options(load_resource_objects PRIVATE ${DDON_WARNINGS})

# The link. Every function the reconstruction lacks becomes one that stops the
# load and names it (cmake/traps.cmake).
ddon_add_trap_linked_executable(load-resource
  OBJECTS load_resource_objects ddon_resource
  LIBRARIES ${DDON_RESOURCE_LIBRARIES}
  LINK_OPTIONS ${DDON_RESOURCE_LINK_OPTIONS})

# The program starts, with every class registered. tests/ loads the game's
# files with it.
add_test(NAME load_resource_starts COMMAND load-resource --classes)
set_tests_properties(load_resource_starts PROPERTIES PASS_REGULAR_EXPRESSION "rStageList\tslt")
