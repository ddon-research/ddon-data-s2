# The layout test: the size of each class that the library loads, and of each
# class that holds a wchar_t, is the game's. They are static_asserts, so
# compiling them is the test, on every platform; the target `layout` compiles
# them alone.
add_library(ddon_layout OBJECT layout.cpp)
target_link_libraries(ddon_layout PRIVATE ddon_platform)
target_compile_options(ddon_layout PRIVATE -w)  # it is the headers of src/
ddon_list_failed_units(layout)
ddon_name_failed_units(ddon_layout IN failed-units check-syntax layout)

if(NOT DDON_RUNS_HERE OR NOT DDON_BUILD_SAMPLES)
  return()
endif()

# The game's files: check-files loads a few of each class with load-resource,
# and what becomes of each must be as files.tsv records it. DDON_ROM names the
# client's `rom` folder with its archives unpacked; without it the test does
# not run, and says so. Every file, against classes.tsv:
#   cmake --build --preset <linux or windows> --target check-all-files
find_package(Threads REQUIRED)
add_library(check_files_objects OBJECT check-files.cpp)
target_compile_features(check_files_objects PRIVATE cxx_std_17)
target_compile_options(check_files_objects PRIVATE ${DDON_WARNINGS})
target_link_libraries(check_files_objects PRIVATE Threads::Threads)
ddon_name_failed_units(check_files_objects)
add_executable(check-files $<TARGET_OBJECTS:check_files_objects>)
set_target_properties(check-files PROPERTIES LINKER_LANGUAGE CXX)
target_link_libraries(check-files PRIVATE Threads::Threads)
add_dependencies(check-files failed-units)
target_link_options(check-files PRIVATE ${DDON_LINK_OPTIONS})
set(ddon_game_files check-files --program $<TARGET_FILE:load-resource>
  --tables ${CMAKE_CURRENT_SOURCE_DIR} --report ${CMAKE_CURRENT_BINARY_DIR}/game-files.txt)
file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/game-files.txt "Game files: NOT RUN\n")
add_test(NAME game_files COMMAND ${ddon_game_files})
set_tests_properties(game_files PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 1800)
add_custom_target(check-all-files COMMAND ${ddon_game_files} --all
  COMMENT "Loading every file of the game" USES_TERMINAL VERBATIM)
# Both tables written anew, after a change that is meant to move them.
add_custom_target(record-game-files COMMAND ${ddon_game_files} --write
  COMMENT "Recording every file of the game" USES_TERMINAL VERBATIM)
add_dependencies(check-all-files load-resource)
add_dependencies(record-game-files load-resource)
# The workflow's last step: CTest's summary calls a test that did not run a
# success, so the last line says what became of the game's files.
add_custom_target(test-summary
  COMMAND ${CMAKE_COMMAND} -E cat ${CMAKE_CURRENT_BINARY_DIR}/game-files.txt
  COMMENT "The tests' end" VERBATIM)
