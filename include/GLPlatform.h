#pragma once
// Core-profile OpenGL entry points are exported directly by Apple's framework
// (no loader like GLEW/GLAD is needed on macOS up to GL 4.1 core).
#define GL_SILENCE_DEPRECATION
#include <GLFW/glfw3.h>
#include <OpenGL/gl3.h>
