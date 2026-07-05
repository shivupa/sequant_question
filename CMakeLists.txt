cmake_minimum_required(VERSION 3.20)
project(sequant_product_refav_mwe CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# SeQuant's current upstream default branch is master
# (origin/HEAD -> origin/master as of this repro).  Override with
# -DSEQUANT_GIT_TAG=main if the project renames the branch.
set(SEQUANT_GIT_TAG "master" CACHE STRING "SeQuant branch, tag, or commit")

FetchContent_Declare(
  SeQuant
  GIT_REPOSITORY https://github.com/ValeevGroup/SeQuant.git
  GIT_TAG        ${SEQUANT_GIT_TAG}
)
FetchContent_MakeAvailable(SeQuant)

add_executable(product_refav_mwe product_refav_mwe.cpp)
target_link_libraries(product_refav_mwe PRIVATE SeQuant::SeQuant)
target_link_options(product_refav_mwe PRIVATE -rdynamic)
