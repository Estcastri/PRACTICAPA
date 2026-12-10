#pragma once

// Single place to include OpenGL / GLU / GLUT.
// Every class that needs OpenGL includes "GLIncludes.h" instead of
// <GL/glut.h> directly, because macOS keeps these headers in other folders.

#if defined(__APPLE__)
    #include <OpenGL/gl.h>
    #include <OpenGL/glu.h>
    #include <GLUT/glut.h>
#else
    #include <GL/gl.h>
    #include <GL/glu.h>
    #include <GL/glut.h>
#endif