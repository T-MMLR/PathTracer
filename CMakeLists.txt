# CMakeList.txt : projet CMake pour PathTracer, incluez la source et définissez
# la logique spécifique au projet ici.
#
cmake_minimum_required (VERSION 3.8)

project ("PathTracer")

# Ajoutez une source à l'exécutable de ce projet.
add_executable (PathTracer WIN32 "PathTracer.cpp" "PathTracer.h" "src/math/vector.h" "src/util/check.h" "src/math/ray.h" "src/math/matrix2.h" "src/scene/SceneLoader.h" "src/scene/SceneLoader.cpp"  "src/scene/Scene.h" "src/scene/Scene.cpp" "src/scene/SceneNode.h" "src/scene/SceneNode.cpp" "src/shapes/Shape.h" "src/shapes/Shape.cpp" "src/math/matrix3.h" "src/shapes/Triangle.h" "src/shapes/Triangle.cpp"   "src/shapes/TriangleMesh.h" "src/shapes/TriangleMesh.cpp" "src/math/matrix4.h"  "src/camera/Camera.h" "src/camera/Camera.cpp" "src/film/Film.h" "src/film/Film.cpp" "src/math/common.h" "src/film/FilmTile.h" "src/util/Semaphore.h" "src/film/FilmTile.cpp" "src/film/AOV.h" "src/math/bounds.h" "src/util/Progress.h" "src/render/RenderTileTask.h" "src/render/RenderTileTask.cpp" "src/render/Renderer.h" "src/render/Renderer.cpp" "src/generated/CIEMatchingFunctions.h" "src/color/CIE.h" "src/color/Spectrum.cpp" "src/color/Spectrum.h"  "src/util/Progress.cpp" "src/color/RGBUtil.h" "src/color/Color.h" "src/color/Color.cpp" "src/render/PathTracing.h" "src/render/PathTracing.cpp" "src/material/Material.h" "src/material/Material.cpp" "src/color/Smits1999.h"  "src/shapes/CompoundShape.h" "src/shapes/CompoundShape.cpp" "src/material/BRDF.h")
if(MSVC)
  add_compile_options(/W4 /WX /fsanitize=address)
else()
  add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

set_property(TARGET PathTracer PROPERTY CXX_STANDARD 23)

find_package(OpenImageIO CONFIG REQUIRED)
target_link_libraries(PathTracer PRIVATE OpenImageIO::OpenImageIO)
find_package(assimp CONFIG REQUIRED)
target_link_libraries(PathTracer PRIVATE assimp::assimp)
target_include_directories(PathTracer PRIVATE "")
target_include_directories(PathTracer PRIVATE "src/")
target_include_directories(PathTracer PRIVATE "src/math/")
target_include_directories(PathTracer PRIVATE "src/util/")
target_include_directories(PathTracer PRIVATE "src/scene/")
target_include_directories(PathTracer PRIVATE "src/shapes/")
target_include_directories(PathTracer PRIVATE "src/camera/")
target_include_directories(PathTracer PRIVATE "src/render/")
target_include_directories(PathTracer PRIVATE "src/color/")
target_include_directories(PathTracer PRIVATE "src/material/")

set(CMAKE_CTEST_ARGUMENTS "--output-on-failure;${CMAKE_CTEST_ARGUMENTS}")
enable_testing()
add_subdirectory("tests")
