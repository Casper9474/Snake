cmake_minimum_required(VERSION 3.28)

# Enable Hot Reload for MSVC compilers if supported.
if(POLICY CMP0141)
        cmake_policy(SET CMP0141 NEW)
        set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
                "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>"
        )
endif()

project(Snake VERSION 1.2.2 LANGUAGES CXX)

include(FetchContent)
FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.1
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM
)
FetchContent_MakeAvailable(SFML)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCE_DIR}/src/main.cpp)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)

target_sources(
        ${PROJECT_NAME}
        PUBLIC
        FILE_SET CXX_MODULES
        FILES
        ${PROJECT_SOURCE_DIR}/src/direction.cppm
        ${PROJECT_SOURCE_DIR}/src/coordinate.cppm
        ${PROJECT_SOURCE_DIR}/src/gameSettings.cppm
        ${PROJECT_SOURCE_DIR}/src/snake.cppm
        ${PROJECT_SOURCE_DIR}/src/map.cppm
        ${PROJECT_SOURCE_DIR}/src/renderer.cppm
        ${PROJECT_SOURCE_DIR}/src/inputHandler.cppm
        ${PROJECT_SOURCE_DIR}/src/food.cppm
        ${PROJECT_SOURCE_DIR}/src/user.cppm
        ${PROJECT_SOURCE_DIR}/src/scoreManager.cppm
        ${PROJECT_SOURCE_DIR}/src/score.cppm
        ${PROJECT_SOURCE_DIR}/src/gameState.cppm
        ${PROJECT_SOURCE_DIR}/src/colors.cppm
)

target_link_libraries(${PROJECT_NAME} PRIVATE SFML::Graphics)

configure_file(
        ${PROJECT_SOURCE_DIR}/include/projectName.hpp.in
        ${PROJECT_BINARY_DIR}/include/projectName.hpp
)

target_include_directories(${PROJECT_NAME} PRIVATE ${PROJECT_BINARY_DIR}/include)
target_include_directories(${PROJECT_NAME} PRIVATE ${PROJECT_SOURCE_DIR}/include)

if(WIN32)
        set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE TRUE)
        target_compile_definitions(${PROJECT_NAME} PRIVATE WINDOWS_APP)
endif()
