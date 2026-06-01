add_executable(test_job_data_format test_job_data_format.cpp)
target_link_libraries(test_job_data_format PRIVATE rfmel)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(test_job_data_format PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
add_test(NAME test_job_data_format COMMAND test_job_data_format)
