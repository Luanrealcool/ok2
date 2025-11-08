cmake_minimum_required(VERSION 3.10)
project(quanlyhanghoa2)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(.)

# Thêm tất cả file source
add_executable(quanlyhanghoa2
        HangHoa.cpp
        HangHoa.h
        KhoHang.cpp
        KhoHang.h
        DoThi.cpp
        DoThi.h
        XeGiaoHang.cpp
        XeGiaoHang.h
        SDL_Visualizer.cpp
        SDL_Visualizer.h
        Utils.cpp
        Utils.h
        main.cpp
)

# Cấu hình SDL2
set(SDL2_PATH "D:/SDL2-devel-2.32.8-mingw/SDL2-2.32.8/x86_64-w64-mingw32")
set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake_modules)

find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIR})

# Link thư viện SDL2
target_link_libraries(${PROJECT_NAME} ${SDL2_LIBRARY})

# QUAN TRỌNG: BẮT BUỘC hiển thị console
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
            LINK_FLAGS "-mconsole"
    )
    # Loại bỏ SDL2main để tránh conflict
    target_link_libraries(${PROJECT_NAME} -Wl,--subsystem,console)
endif()

# Tạo thư mục data nếu chưa có (Windows)
if(WIN32)
    add_custom_command(TARGET quanlyhanghoa2 POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory
            "$<TARGET_FILE_DIR:quanlyhanghoa2>/data"
    )
endif()