file(GLOB TESTS_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*.cc")

foreach(item ${TESTS_SOURCES})
    get_filename_component(FILE_STEM "${item}" NAME_WE)
    add_executable(${FILE_STEM} "${item}")

    target_link_libraries(${FILE_STEM} PUBLIC utils formatter sink core filter)

    target_compile_features(${FILE_STEM} PUBLIC cxx_std_17)

    set_target_properties(${FILE_STEM} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
    )

    add_test(NAME ${FILE_STEM} COMMAND ${FILE_STEM})
endforeach()