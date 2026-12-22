cmake_minimum_required(VERSION 3.16)

project(scrollworks VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

# -----------------------------------------------------------------------------
# Engine library: all the code except main. Keeping it as a library makes it
# easy to add tests (QtTest) and other front-ends later without duplication.
# -----------------------------------------------------------------------------
qt_add_library(scrollworks_engine STATIC
    src/util/TextUtils.h            src/util/TextUtils.cpp

    src/core/ActionResult.h
    src/core/Direction.h            src/core/Direction.cpp
    src/core/Entity.h               src/core/Entity.cpp
    src/core/Item.h                 src/core/Item.cpp
    src/core/KeyItem.h              src/core/KeyItem.cpp
    src/core/LightSource.h          src/core/LightSource.cpp
    src/core/ItemContainer.h        src/core/ItemContainer.cpp
    src/core/Door.h                 src/core/Door.cpp
    src/core/Exit.h
    src/core/Room.h                 src/core/Room.cpp
    src/core/Npc.h                  src/core/Npc.cpp
    src/core/Player.h               src/core/Player.cpp
    src/core/World.h                src/core/World.cpp

    src/dialogue/Dialogue.h         src/dialogue/Dialogue.cpp
    src/dialogue/DialogueRunner.h   src/dialogue/DialogueRunner.cpp

    src/io/Console.h                src/io/Console.cpp

    src/loader/JsonHelpers.h        src/loader/JsonHelpers.cpp
    src/loader/ItemFactory.h        src/loader/ItemFactory.cpp
    src/loader/WorldLoader.h        src/loader/WorldLoader.cpp

    src/engine/Scope.h              src/engine/Scope.cpp
    src/engine/GameContext.h        src/engine/GameContext.cpp
    src/engine/RoomPresenter.h      src/engine/RoomPresenter.cpp
    src/engine/Game.h               src/engine/Game.cpp

    src/commands/Command.h          src/commands/Command.cpp
    src/commands/CommandParser.h    src/commands/CommandParser.cpp
    src/commands/CommandRegistry.h  src/commands/CommandRegistry.cpp
    src/commands/BuiltinCommands.h  src/commands/BuiltinCommands.cpp
    src/commands/ObservationCommands.h src/commands/ObservationCommands.cpp
    src/commands/MovementCommands.h src/commands/MovementCommands.cpp
    src/commands/ItemCommands.h     src/commands/ItemCommands.cpp
    src/commands/DoorCommands.h     src/commands/DoorCommands.cpp
    src/commands/SocialCommands.h   src/commands/SocialCommands.cpp
    src/commands/SystemCommands.h   src/commands/SystemCommands.cpp
)

target_include_directories(scrollworks_engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(scrollworks_engine PUBLIC Qt6::Core)

if(MSVC)
    target_compile_options(scrollworks_engine PRIVATE /W4 /utf-8)
else()
    target_compile_options(scrollworks_engine PRIVATE -Wall -Wextra -Wpedantic)
endif()

# -----------------------------------------------------------------------------
# Terminal executable
# -----------------------------------------------------------------------------
qt_add_executable(scrollworks src/main.cpp)
target_link_libraries(scrollworks PRIVATE scrollworks_engine)

include(GNUInstallDirs)
install(TARGETS scrollworks
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
# Example games shipped with the repository.
install(DIRECTORY examples/ DESTINATION ${CMAKE_INSTALL_DATADIR}/scrollworks/examples)
