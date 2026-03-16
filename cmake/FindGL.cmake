find_path (EGL_INCLUDE_DIR egl.h
	PATHS /usr/include/EGL
	DOC "The directory where egl.h resides"
)

find_path (GLES_INCLUDE_DIR gl2.h
	PATHS /usr/include/GLES2
	DOC "The directory where gl2.h resides"
)

find_library (EGL_LIBRARY libEGL.so
	PATHS /usr/lib
	DOC "The directory where libEGL resides"
)

find_library (GLES2_LIBRARY libGLESv2.so
	PATHS /usr/lib
	DOC "The directory where libGLESv2 resides"
)

if (EGL_INCLUDE_DIR AND GLES_INCLUDE_DIR AND EGL_LIBRARY AND GLES2_LIBRARY)
	set (EGL_GLES_FOUND 1)
else()
	message(STATUS "Could not find EGL/GLES library.")	
endif ()

mark_as_advanced (
	EGL_LIBRARY
	GLES2_LIBRARY
	EGL_INCLUDE_DIR
	GLES_INCLUDE_DIR
)

mark_as_advanced (
	EGL_GLES_FOUND
)
