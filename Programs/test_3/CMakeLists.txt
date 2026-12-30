

add_executable(test_3
    Source/test_layout.cpp
    Source/main.cpp
)

target_include_directories(test_3 PUBLIC ../../ThirdParty/skia/src)
target_link_directories(test_3 PUBLIC ../../ThirdParty/skia/out/${CMAKE_BUILD_TYPE})

set(LIBRARIES SkiaGui)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    list(APPEND LIBRARIES opengl32 Dwrite)
else()
    list(APPEND LIBRARIES GL freetype fontconfig)
endif()

target_link_libraries(test_3 PUBLIC ${LIBRARIES}) 
