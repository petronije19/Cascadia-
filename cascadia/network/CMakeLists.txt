set(NETWORK_HEADERS
    server.h
    client.h
)

set(NETWORK_SOURCES
    server.cpp
    client.cpp
)

add_library(network_lib
    ${NETWORK_HEADERS}
    ${NETWORK_SOURCES}
)

target_link_libraries(network_lib
    PRIVATE
    Qt6::Network
    Qt6::Widgets
)

target_include_directories(network_lib
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)