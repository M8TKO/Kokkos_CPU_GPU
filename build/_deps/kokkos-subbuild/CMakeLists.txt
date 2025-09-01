# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.25.1)

# We name the project and the target for the ExternalProject_Add() call
# to something that will highlight to the user what we are working on if
# something goes wrong and an error message is produced.

project(kokkos-populate NONE)



include(ExternalProject)
ExternalProject_Add(kokkos-populate
                     "UPDATE_DISCONNECTED" "False" "DOWNLOAD_EXTRACT_TIMESTAMP" "TRUE" "URL" "https://github.com/kokkos/kokkos/archive/refs/tags/4.5.01.zip"
                    SOURCE_DIR          "/home/petricic1/Desktop/JSC/Learning/Testing/build/_deps/kokkos-src"
                    BINARY_DIR          "/home/petricic1/Desktop/JSC/Learning/Testing/build/_deps/kokkos-build"
                    CONFIGURE_COMMAND   ""
                    BUILD_COMMAND       ""
                    INSTALL_COMMAND     ""
                    TEST_COMMAND        ""
                    USES_TERMINAL_DOWNLOAD  YES
                    USES_TERMINAL_UPDATE    YES
                    USES_TERMINAL_PATCH     YES
)


