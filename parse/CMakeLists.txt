
add_library(ImageParser imageParser.cpp vector.cpp image.cpp colorUtils.cpp)

add_library(Parse boardParser.cpp tableParser.cpp counterParser.cpp)

target_link_libraries(Parse PRIVATE ImageParser)
