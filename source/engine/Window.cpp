#include "Window.h"
#include "Data.h"

void Window::Create(int width, int height, const char* title)
{
	glfwInit();
	window = glfwCreateWindow(width, height, title, nullptr, nullptr);
	if (!window)
	{
		std::cerr << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return ;
	}

	glfwMakeContextCurrent(window);
	glfwShowWindow(window);

	gladLoadGL();
	glEnable(GL_DEPTH_TEST);
}

void Window::Use()
{
	glfwSwapBuffers(window);
	glfwPollEvents();
}

void Window::Delete()
{
	glfwDestroyWindow(window);
	glfwTerminate();
}