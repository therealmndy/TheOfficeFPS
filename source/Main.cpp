#include <iostream>
#include "glad/glad/glad.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Shader.h"
#include "Texture.h"
#include "Data.h"
#include "Camera.h"

int main()
{
	glfwInit();
	window = glfwCreateWindow(1000, 800, "The Office FPS", nullptr, nullptr);
	if (!window)
	{
		std::cerr << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);
	glfwShowWindow(window);

	gladLoadGL();

	Shader shaderProgram = Shader();
	Texture texture = Texture();
	Camera camera = Camera();

	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetWindowUserPointer(window, &camera);
	glfwSetCursorPosCallback(window, Camera::mouse_callback);

	glEnable(GL_DEPTH_TEST);

	std::string vertexShaderFile = shaderProgram.get_file_contents("shader/Shader.vert");
	std::string fragmentShaderFile = shaderProgram.get_file_contents("shader/Shader.frag");

	const char* vertexShaderSource = vertexShaderFile.c_str();
	const char* fragmentShaderSource = fragmentShaderFile.c_str();

	shaderProgram.Create(vertexShaderSource, fragmentShaderSource);

	GLuint vao;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	GLuint vbo;
	glGenBuffers(1, &vbo);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	// Position attribute (location = 0, stride = 5 floats)
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	// Texture coord attribute (location = 2 to match Shader.vert, stride = 5 floats)
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(2);

	texture.Create();

	camera.Create();

	shaderProgram.Use();

	glUniformMatrix4fv(shaderProgram.viewLoc, 1, GL_FALSE, glm::value_ptr(camera.view));
	glUniformMatrix4fv(shaderProgram.projLoc, 1, GL_FALSE, glm::value_ptr(camera.projection));

	glm::mat4 model = glm::mat4(1.0f);
	glUniformMatrix4fv(shaderProgram.modelLoc, 1, GL_FALSE, glm::value_ptr(model));

	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	while (!glfwWindowShouldClose(window))
	{
		// Clear both color and depth buffers every frame
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		shaderProgram.Use();

		camera.Use();
		glUniformMatrix4fv(shaderProgram.viewLoc, 1, GL_FALSE, glm::value_ptr(camera.view));

		texture.Use();
		glBindVertexArray(vao);
		glDrawArrays(GL_TRIANGLES, 0, 36);
		glBindVertexArray(0);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glDeleteVertexArrays(1, &vao);
	glDeleteBuffers(1, &vbo);

	shaderProgram.Destroy();
	texture.Delete();

	glfwDestroyWindow(window);
	glfwTerminate();

	return 0;
}