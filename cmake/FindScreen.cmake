message(STATUS "QNX TARGET at $ENV{QNX_TARGET}, HOST at $ENV{QNX_HOST}")

find_path (SCREEN_INCLUDE_DIR screen.h
	PATHS $ENV{QNX_TARGET}/usr/include/screen
	DOC "The directory where screen.h resides"
)

find_library (Screen_LIBRARY libscreen.so
	PATHS $ENV{QNX_TARGET}/aarch64le/usr/lib
	DOC "The directory where libscreen resides"
	NO_CMAKE_ENVIRONMENT_PATH
	NO_CMAKE_PATH
)


if (SCREEN_INCLUDE_DIR AND Screen_LIBRARY)
	set (Screen_FOUND 1)
else()
	message(STATUS "Could not find SCREEN.")	
endif ()

mark_as_advanced (
	Screen_LIBRARY
	SCREEN_INCLUDE_DIR
)

mark_as_advanced (
	Screen_FOUND
)
