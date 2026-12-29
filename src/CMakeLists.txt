file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS *.cpp)

add_executable(renderer ${SOURCES})
target_include_directories(renderer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(renderer PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(renderer PRIVATE SDL3::SDL3)

#if(CMAKE_BUILD_TYPE STREQUAL "Debug")
 #   target_compile_options(renderer PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
  #  target_link_options(renderer PRIVATE -fsanitize=address,undefined)
#endif()
