find_package(Qt6 COMPONENTS Core Test Network REQUIRED)

enable_testing()

set(TEST_HEADERS
    ${CMAKE_SOURCE_DIR}/tests/test_invertedindex.h
    ${CMAKE_SOURCE_DIR}/tests/test_searchengine.h
)

set(TEST_SOURCES
    test_main.cpp
    test_invertedindex.cpp
    test_searchengine.cpp
)

qt_add_executable(corporate_search_tests
    ${TEST_SOURCES}
    ${TEST_HEADERS}
)

target_include_directories(corporate_search_tests PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(corporate_search_tests PRIVATE corporate_search_lib Qt6::Core Qt6::Test)
target_compile_features(corporate_search_tests PRIVATE cxx_std_23)

add_test(NAME CorporateSearchTests COMMAND corporate_search_tests)
