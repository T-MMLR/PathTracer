Spectral PBR path tracer with CPU multithreaded computation.

Scenes are exported from Blender.

# Installation

Please install `vcpkg` first in the directory of your choice : [https://github.com/Microsoft/vcpkg](https://github.com/Microsoft/vcpkg).

*Note : you may have to add the vcpkg installation directory to the PATH.*

Add vcpkg as the toolchain of the CMake project : click on "Manage Configurations", which opens a CMakePresets.json file.

To the "windows-base" preset, add the following entry :
```json
"cacheVariables": {
            ...
            "CMAKE_TOOLCHAIN_FILE": "C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
            ...
}
```

Here, replace "C:/vcpkg/" with the vcpkg installation directory.

Install OpenImageIO : `vcpkg install openimageio` (you may also have to run `vcpkg install openimageio:x64-windows`).

Finally, add to CMakeLists.txt :

```cmake
find_package(OpenImageIO CONFIG REQUIRED)
target_link_libraries(PathTracer PRIVATE OpenImageIO::OpenImageIO)    
```

Install Assimp : `vcpkg install assimp` (you may also have to run `vcpkg install assimp:x64-windows`).

Add to CMakeLists.txt :

```cmake
find_package(assimp CONFIG REQUIRED)
target_link_libraries(PathTracer PRIVATE assimp::assimp)
```

# Importing Blender models
- When exporting to FBX, apply a 0.01 scale ("FBX ALL" in "Apply Scalings")
- Set "Forward" to "-Z Forward" and "Up" to "Y Up"
- Check "Apply Unit"
- Uncheck "Apply Transform" and "Use Space Transform"

