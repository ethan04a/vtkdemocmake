cmake_minimum_required(VERSION 3.10)
project(vtkDemovscode)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# ===================== 你的路径 =====================
set(QT_PATH "C:/Qt/Qt5.9.7/5.9.7/msvc2017_64")
set(VTK_PATH "C:/Program Files (x86)/VTK")
set(Qt5_DIR "${QT_PATH}/lib/cmake/Qt5" CACHE PATH "" FORCE)

# ===================== MSVC 配置 =====================
if(MSVC)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /MDd /utf-8")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /MD /utf-8")
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
endif()

# ===================== Qt 配置 =====================
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
find_package(Qt5 REQUIRED COMPONENTS Widgets Core Gui)

# ===================== 🔥 跳过错误VTK配置，手动配置VTK =====================
include_directories(${VTK_PATH}/include/vtk-8.2)
link_directories(${VTK_PATH}/lib)
file(GLOB VTK_LIBS ${VTK_PATH}/lib/*.lib)

# ===================== 工程文件 =====================
file(GLOB_RECURSE SRC_FILES src/*.cpp src/*.h src/*.ui)
add_executable(${PROJECT_NAME} WIN32 ${SRC_FILES})

# ===================== 链接库 =====================
target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Widgets Qt5::Core Qt5::Gui ${VTK_LIBS})

# ===================== 【修复语法错误】复制 Qt DLL + 平台插件 =====================
set(OUT_DIR $<TARGET_FILE_DIR:${PROJECT_NAME}>)
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    # 复制Qt核心DLL
    COMMAND $<$<CONFIG:Debug>:${CMAKE_COMMAND}> -E copy_if_different "${QT_PATH}/bin/Qt5Cored.dll" ${OUT_DIR}
    COMMAND $<$<CONFIG:Debug>:${CMAKE_COMMAND}> -E copy_if_different "${QT_PATH}/bin/Qt5Guid.dll" ${OUT_DIR}
    COMMAND $<$<CONFIG:Debug>:${CMAKE_COMMAND}> -E copy_if_different "${QT_PATH}/bin/Qt5Widgetsd.dll" ${OUT_DIR}
    COMMAND $<$<CONFIG:Release>:${CMAKE_COMMAND}> -E copy_if_different "${QT_PATH}/bin/Qt5Core.dll" ${OUT_DIR}
    COMMAND $<$<CONFIG:Release>:${CMAKE_COMMAND}> -E copy_if_different "${QT_PATH}/bin/Qt5Gui.dll" ${OUT_DIR}
    COMMAND $<$<CONFIG:Release>:${CMAKE_COMMAND}> -E copy_if_different "${QT_PATH}/bin/Qt5Widgets.dll" ${OUT_DIR}
    # 创建platforms文件夹 + 复制Qt平台插件
    COMMAND ${CMAKE_COMMAND} -E make_directory ${OUT_DIR}/platforms
    COMMAND $<$<CONFIG:Debug>:${CMAKE_COMMAND}> -E copy_if_different "${QT_PATH}/plugins/platforms/qwindowsd.dll" ${OUT_DIR}/platforms/
    COMMAND $<$<CONFIG:Release>:${CMAKE_COMMAND}> -E copy_if_different "${QT_PATH}/plugins/platforms/qwindows.dll" ${OUT_DIR}/platforms/
    # 复制VTK DLL
    COMMAND $<$<CONFIG:Debug>:${CMAKE_COMMAND}> -E copy_directory "${VTK_PATH}/bin/Debug" ${OUT_DIR}
    COMMAND $<$<CONFIG:Release>:${CMAKE_COMMAND}> -E copy_directory "${VTK_PATH}/bin/Release" ${OUT_DIR}
    COMMENT "✅ 所有依赖复制完成"
)