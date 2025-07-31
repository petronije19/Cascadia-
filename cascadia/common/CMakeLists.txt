set(COMMON_HEADERS
    playerData.h
)

set(COMMON_SOURCES
    playerData.cpp
)

add_library(common_lib
    ${COMMON_HEADERS}
    ${COMMON_SOURCES}
)

target_link_libraries(common_lib
    PUBLIC Qt6::Core
)

target_include_directories(common_lib
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)