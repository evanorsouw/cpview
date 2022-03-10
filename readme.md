Open CMake project in VS2019:
- download and install Qt (6.2.3 at the time of this writing)
- change searchpath in top-level CMakeFile accordingly:
	e.g.:  set(CMAKE_PREFIX_PATH "d:\\Qt\\6.2.3\\msvc2019_64")
- add QT binary path d:\Qt\6.2.3\msvc2019_64\bin to the PATH environment
- select 'Open Folder' and select the root of the project.
