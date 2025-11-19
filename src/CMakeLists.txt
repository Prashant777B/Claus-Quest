file(GLOB_RECURSE SOURCES
    "*.cpp"
    "game/*.cpp"
    "scenes/*.cpp"
)

add_executable(ClausQuest ${SOURCES})

# Include the SFML include folder
target_include_directories(ClausQuest PRIVATE
    ${SFML_INCLUDE_DIR}
    ${CMAKE_SOURCE_DIR}/src
)

# Link SFML 2.x libraries (lowercase names!)
target_link_libraries(ClausQuest PRIVATE
    sfml-system
    sfml-window
    sfml-graphics
    sfml-audio
)