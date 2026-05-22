find_package(Qt6 COMPONENTS Core Widgets Network REQUIRED)

set(LIB_SOURCES
    Document.cpp
    InvertedIndex.cpp
    SearchEngine.cpp
    QueryProcessor.cpp
    WebPageFetcher.cpp
)

set(SRC_HEADERS
    ${CMAKE_SOURCE_DIR}/include/Document.h
    ${CMAKE_SOURCE_DIR}/include/InvertedIndex.h
    ${CMAKE_SOURCE_DIR}/include/SearchEngine.h
    ${CMAKE_SOURCE_DIR}/include/QueryProcessor.h
    ${CMAKE_SOURCE_DIR}/include/MainWindow.h
)

set(EXE_SOURCES
    main.cpp
    MainWindow.cpp
)

set(RESOURCE_FILES
    ${CMAKE_SOURCE_DIR}/resources/resources.qrc
)

add_library(corporate_search_lib STATIC
    ${LIB_SOURCES}
)

target_include_directories(corporate_search_lib PUBLIC ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(corporate_search_lib PUBLIC Qt6::Core Qt6::Network)

target_compile_features(corporate_search_lib PRIVATE cxx_std_23)

qt_add_executable(corporate_search
    ${EXE_SOURCES}
    ${SRC_HEADERS}
    ${RESOURCE_FILES}
)

target_include_directories(corporate_search PRIVATE ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(corporate_search PRIVATE corporate_search_lib Qt6::Widgets)

target_compile_features(corporate_search PRIVATE cxx_std_23)
