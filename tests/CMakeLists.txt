add_executable (TestVectors test_vectors.cpp "../src/math/vector.h")
target_include_directories(TestVectors PUBLIC "../src/math/")
target_include_directories(TestVectors PUBLIC "../src/util/")
add_test (NAME TestVectors COMMAND TestVectors)