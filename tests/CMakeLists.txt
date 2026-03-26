find_package(Qt6 REQUIRED COMPONENTS Test)

set(CMAKE_AUTOMOC ON)

qt_add_executable(tst_imagecache
    tst_imagecache.cpp
)

target_link_libraries(tst_imagecache PRIVATE
    QImageCache
    Qt6::Test
    Qt6::Gui
)

# Apply coverage flags to the test binary.
if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(tst_imagecache PRIVATE --coverage -O0 -g)
    target_link_options(tst_imagecache PRIVATE --coverage)
endif()

add_test(NAME QImageCache COMMAND tst_imagecache)
