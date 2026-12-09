cmake_minimum_required(VERSION 3.16)
project(Tetris LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
set(SFML_REPO "https://github.com")
FetchContent_Declare(
    SFML
    GIT_REPOSITORY "${SFML_REPO}/SFML/SFML.git"
    GIT_TAG 2.6.2
    GIT_SHALLOW ON
)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(SFML)

add_executable(${PROJECT_NAME}
    main.cpp
    controller/Controller.cpp
    controller/InputManager.cpp
    model/Board.cpp
    model/Cell.cpp
    model/MainModel.cpp
    model/Tetramino.cpp
    model/TetraminoStrategy/IStrategy.cpp
    model/TetraminoStrategy/JStrategy.cpp
    model/TetraminoStrategy/LStrategy.cpp
    model/TetraminoStrategy/OStrategy.cpp
    model/TetraminoStrategy/SStrategy.cpp
    model/TetraminoStrategy/TStrategy.cpp
    model/TetraminoStrategy/TetraminoStrategyFabric.cpp
    model/TetraminoStrategy/ZStrategy.cpp
    view/CompositeDrawingStrategy.cpp
    view/DrawStrategy/BoardStrategy.cpp
    view/DrawStrategy/Ending1Strategy.cpp
    view/DrawStrategy/Ending2Strategy.cpp
    view/DrawStrategy/OpeningStrategy.cpp
    view/DrawStrategy/ScoreStrategy.cpp
    view/MainView.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(${PROJECT_NAME} PRIVATE sfml-graphics sfml-window sfml-system)

if(WIN32)
    add_custom_command(
        TARGET ${PROJECT_NAME}
        COMMENT "Copy OpenAL/SFML DLLs"
        PRE_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:${PROJECT_NAME}>
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMAND_EXPAND_LISTS
    )
endif()
