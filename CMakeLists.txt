cmake_minimum_required(VERSION 3.1...3.27)

project(
  Avanguard_batch
  VERSION 1.0
  LANGUAGES CXX)

set (CMAKE_CXX_STANDARD 20)


add_subdirectory(parse)
add_subdirectory(solve)
add_subdirectory(batch)

add_library(Executor batch/executor.cpp board.cpp fsUtils.cpp)
target_link_libraries(Executor PRIVATE Print Forecaster Diagnoser Parse)

add_executable(avng mainBatch.cpp batch/args.cpp)
target_link_libraries(avng PRIVATE Executor)

add_subdirectory(tests)
target_link_libraries(tests PRIVATE Executor gtest)