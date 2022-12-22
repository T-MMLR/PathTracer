# CMakeList.txt : projet CMake pour PathTracer, incluez la source et définissez
# la logique spécifique au projet ici.
#
cmake_minimum_required (VERSION 3.8)

project ("PathTracer")

# Ajoutez une source à l'exécutable de ce projet.
add_executable (PathTracer WIN32 "PathTracer.cpp" "PathTracer.h" "src/math/vector.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET PathTracer PROPERTY CXX_STANDARD 20)
endif()
find_package(OpenImageIO CONFIG REQUIRED)
target_link_libraries(PathTracer PRIVATE OpenImageIO::OpenImageIO)
find_package(assimp CONFIG REQUIRED)
target_link_libraries(PathTracer PRIVATE assimp::assimp)

# TODO: Ajoutez des tests et installez des cibles si nécessaire.
