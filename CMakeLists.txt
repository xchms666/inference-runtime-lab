cmake_minimum_required(VERSION 3.20)
project(inference_runtime_lab VERSION 0.0.1 LANGUAGES CXX)

option(IRL_ENABLE_SANITIZERS "Enable ASan and UBSan in builds" OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(irl_core STATIC
  src/status.cpp
  src/tensor.cpp
)
target_include_directories(irl_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(irl_core PRIVATE -Wall -Wextra -Wpedantic -Werror)

if(IRL_ENABLE_SANITIZERS)
  target_compile_options(irl_core PUBLIC -fsanitize=address,undefined -fno-omit-frame-pointer)
  target_link_options(irl_core PUBLIC -fsanitize=address,undefined)
endif()

include(CTest)
if(BUILD_TESTING)
  add_executable(tensor_test tests/tensor_test.cpp)
  target_link_libraries(tensor_test PRIVATE irl_core)
  target_compile_options(tensor_test PRIVATE -Wall -Wextra -Wpedantic -Werror)
  add_test(NAME tensor_test COMMAND tensor_test)
endif()
