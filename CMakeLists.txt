cmake_minimum_required(VERSION 3.16)
project(CppGames VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(RAYLIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/3rdParty/raylib_msvc16)

add_executable(${PROJECT_NAME} ./src/main.cpp)

target_sources(${PROJECT_NAME} PRIVATE
    ./src/config.hpp

    3rdParty/raylib_msvc16/include/raylib.h
    3rdParty/spdlog/include/spdlog/spdlog.h
    3rdParty/raygui/raygui.h

    src/common/logger.hpp
    src/common/logger.cpp
    src/common/utils.hpp
    src/common/utils.cpp
    src/common/raygui_impl.cpp

    src/game/fps/fps.hpp
    src/game/fps/fps.cpp

    src/game/tetris/assets.hpp
    src/game/tetris/grid.hpp
    src/game/tetris/render.hpp
    src/game/tetris/render.cpp
    src/game/tetris/tetris.hpp
    src/game/tetris/tetris.cpp

    # src/math/EulerAngle.hpp
    # src/math/MathAlgorithm.cpp
    # src/math/MathAlgorithm.hpp
    # src/math/MathUtil.hpp
    # src/math/Matrix.cpp
    # src/math/Matrix.hpp
    # src/math/Quaternion.cpp
    # src/math/Quaternion.hpp
    # src/math/Vec2.hpp
    # src/math/Vec3.hpp
    # src/math/Vec4.hpp
)


target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/common
    ${CMAKE_CURRENT_SOURCE_DIR}/3rdParty/spdlog/include
    ${CMAKE_CURRENT_SOURCE_DIR}/3rdParty/raylib_msvc16/include
    ${CMAKE_CURRENT_SOURCE_DIR}/3rdParty/raygui
)

target_link_directories(${PROJECT_NAME} PRIVATE ${RAYLIB_DIR}/lib)

target_link_libraries(${PROJECT_NAME} PRIVATE raylibdll winmm ole32 shell32)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${RAYLIB_DIR}/lib/raylib.dll"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
)



if(MSVC)
    # Release 走窗口子系统：不给控制台窗口，日志只进 log.txt（该文件本就是正常的 UTF-8）。
    # Debug 保留控制台子系统，便于直接看运行日志。
    # 入口是 main()（非 WinMain），/SUBSYSTEM:WINDOWS 默认要找 WinMain，故显式指定 CRT 入口
    target_link_options(${PROJECT_NAME} PRIVATE 
        $<$<CONFIG:Release>:/SUBSYSTEM:WINDOWS>
        $<$<CONFIG:Release>:/ENTRY:mainCRTStartup>
    )
    target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)
endif()
