#include <iostream>
#include "glad/glad/glad.h"
#include <GLFW/glfw3.h>

class Window
{
public:
	void Create(int width, int height, const char* title);
	void Use();
	void Delete();
};