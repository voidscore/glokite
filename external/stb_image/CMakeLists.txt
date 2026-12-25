add_library(stb_image STATIC
    stb_image.c
)

add_library(stb::image ALIAS stb_image)

target_include_directories(stb_image PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)