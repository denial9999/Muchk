cmake_minimum_required(VERSION 3.16)
project(muchke VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)

add_library(muchke
    src/muchke.c
    src/muchke.misha.c
    src/muchke.neofetch.c
)

target_include_directories(muchke
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_options(muchke PRIVATE -Wall -Wextra)

set_target_properties(muchke PROPERTIES
    C_STANDARD 17
    C_STANDARD_REQUIRED ON
    VERSION ${PROJECT_VERSION}
    SOVERSION 0
)

# CLI executable: `muchke`
add_executable(muchke_cli src/muchke_cli.c)
set_target_properties(muchke_cli PROPERTIES
    OUTPUT_NAME muchke
    C_STANDARD 17
    C_STANDARD_REQUIRED ON
    INSTALL_RPATH "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}"
)
target_link_libraries(muchke_cli PRIVATE muchke)

enable_testing()
add_executable(test_muchke tests/test_muchke.c)
target_link_libraries(test_muchke PRIVATE muchke)
add_test(NAME smoke_test COMMAND test_muchke)

install(TARGETS muchke muchke_cli
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(FILES include/muchke.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
