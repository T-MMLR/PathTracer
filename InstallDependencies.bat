@ECHO OFF
set BOOST_ROOT=./ext/boost/
set BOOST_SOURCE=./ext/boost_1_81_0/
set ZLIB_ROOT=./ext/zlib/
set TIFF_ROOT=./ext/libtiff/
set JPEG_ROOT=./ext/libjpegturbo/
set EXR_ROOT=./ext/openexr/

set ROOTS_LIST=%BOOST_ROOT% %ZLIB_ROOT% %TIFF_ROOT% %JPEG_ROOT% %EXR_ROOT%

FOR %%d IN (%ROOTS_LIST%) DO ( 
 ECHO Cleaning : %%d
 IF EXIST "%%d" (
  RMDIR /S /Q "%%d"
 ) ELSE (
  ECHO Directory doesn't exist, nothing to clean.
 )
 MKDIR "%%d"
)

REM Installing boost
XCOPY /s "BOOST_SOURCE" "BOOST_ROOT"
PUSHD .
cd {BOOST_ROOT}
bootstrap
b2
POPD

PUSHD .
cd {ZLIB_ROOT}
git clone https://github.com/madler/zlib .
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=. ..
cmake --build . --config Release --target install
del lib\zlib.lib
POPD

PUSHD .
cd {TIFF_ROOT}
git clone https://gitlab.com/libtiff/libtiff.git .
cd build
cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=OFF -DCMAKE_INSTALL_PREFIX=. ..
cmake --build . --target install
POPD

PUSHD .
cd {JPEG_ROOT}
git clone https://github.com/libjpeg-turbo/libjpeg-turbo .
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Release -DENABLE_SHARED=OFF -DCMAKE_INSTALL_PREFIX=. ..
cmake --build . --config Release --target install
POPD

PAUSE