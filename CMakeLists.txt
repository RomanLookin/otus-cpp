cmake_minimum_required(VERSION 3.5)

project(hw37_mlp)
option(WITH_BOOST_TEST "Whether to build Boost test" OFF)
# add_executable(${PROJECT_NAME} "main.cpp")
set(CMAKE_CXX_STANDARD 17)
file(GLOB HRDS
    include/*.h
)
file(GLOB SRCS
    src/*.cpp
)
# include_directories(/usr/include/eigen3)
# find_package(PkgConfig REQUIRED)
# pkg_check_module(EIGEN3 REQUIRED eigen3)
find_package(Eigen3 3.4 REQUIRED NO_MODULE)

set(DEMO_COMMON_HDRS
    demo/helpers.h
)

set(DEMO_COMMON_SRCS
    demo/helpers.cpp
)
add_executable(${PROJECT_NAME} "main.cpp"
    ${DEMO_COMMON_SRCS}
    ${DEMO_COMMON_HDRS}
    ${SRCS}
    ${HRDS}
    )
# target_include_directories(${PROJECT_NAME} PRIVATE ${EIGEN3_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE Eigen3::Eigen)
# set_target_properties(
#        print_ip PROPERTIES
#        CXX_STANDARD 14
#        CXX_STANDARD_REQUIRED ON
#)
set(CMAKE_CXX_EXTENSIONS OFF)      # no vendor-specific extensions
#set_property(TARGET print_ip PROPERTY CXX_STANDARD 20)

if(WITH_BOOST_TEST)
    find_package(Boost COMPONENTS unit_test_framework REQUIRED)
    add_executable(test_version test_version.cpp)

    set_target_properties(test_version PROPERTIES
        CXX_STANDARD 14
        CXX_STANDARD_REQUIRED ON
    )

    set_target_properties(test_version PROPERTIES
        COMPILE_DEFINITIONS BOOST_TEST_DYN_LINK
        INCLUDE_DIRECTORIES ${Boost_INCLUDE_DIR}
    )

    target_link_libraries(test_version
        ${Boost_LIBRARIES}
        helloworld
    )
endif()

if (MSVC)
    target_compile_options(helloworld_cli PRIVATE
        /W4
    )
    target_compile_options(helloworld PRIVATE
        /W4
    )
    if(WITH_BOOST_TEST)
        target_compile_options(test_version PRIVATE
            /W4
        )
    endif()
else ()
    target_compile_options(hw37_mlp PRIVATE
        -Wall -Wextra -pedantic -Werror
    )
    #target_compile_options(helloworld PRIVATE
    #    -Wall -Wextra -pedantic -Werror
    #)
    if(WITH_BOOST_TEST)
        target_compile_options(test_version PRIVATE
            -Wall -Wextra -pedantic -Werror
        )
    endif()
endif()

install(TARGETS hw37_mlp RUNTIME DESTINATION bin)

set(CPACK_GENERATOR DEB)
set(CPACK_PACKAGE_VERSION_MAJOR "0")
set(CPACK_PACKAGE_VERSION_MINOR "0")
set(CPACK_PACKAGE_VERSION_PATCH "0")
set(CPACK_PACKAGE_CONTACT example@example.com)
include(CPack)

if(WITH_BOOST_TEST)
    enable_testing()
    add_test(test_version test_version)
endif()
