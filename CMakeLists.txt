cmake_minimum_required(VERSION 3.19)
project(testlibusb LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(testlibusb
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

# 1. 設定 MSYS2 根目錄路徑
set(MSYS2_DIR "C:/msys64/ucrt64")

# 2. 加入 libusb 標頭檔搜尋路徑
target_include_directories(${PROJECT_NAME} PRIVATE
    "${MSYS2_DIR}/include/libusb-1.0"
)

# 3. 連結 libusb-1.0 函式庫
target_link_libraries(${PROJECT_NAME} PRIVATE
    "${MSYS2_DIR}/lib/libusb-1.0.dll.a"
)

target_link_libraries(testlibusb
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS testlibusb
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET testlibusb
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})


# 4. 編譯完成後自動將 libusb-1.0.dll 複製到執行檔 (.exe) 所在目錄
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${MSYS2_DIR}/bin/libusb-1.0.dll"
    $<TARGET_FILE_DIR:${PROJECT_NAME}>
)