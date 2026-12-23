add_library(kernel STATIC
    src/entry.cpp
    src/app.cpp
)

target_include_directories(kernel PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(kernel PRIVATE
    platform_hal
    plc_options
)
