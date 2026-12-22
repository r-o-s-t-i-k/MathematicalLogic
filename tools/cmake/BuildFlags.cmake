set(CMAKE_C_FLAGS_ASAN "-g -fsanitize=address,undefined -fno-sanitize-recover=all"
  CACHE STRING "C Compiler flags in asan build"
  FORCE)
set(CMAKE_CXX_FLAGS_ASAN "-g -fsanitize=address,undefined -fno-sanitize-recover=all"
  CACHE STRING "CXX Compiler flags in asan build"
  FORCE)
