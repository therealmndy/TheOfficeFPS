#include <iostream>
#include "glad/glad/glad.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Shader.h"
#include "Texture.h"
#include "Data.h"

int main()
{
	glfwInit();
	GLFWwindow* window = glfwCreateWindow(1000, 800, "The Office FPS", nullptr, nullptr);
	if (!window)
	{
		std::cerr << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);
	glfwShowWindow(window);

	gladLoadGL();

	glEnable(GL_DEPTH_TEST);

	Shader shaderProgram = Shader();
	Texture texture = Texture();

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

	glm::mat4 view = glm::mat4(1.0f);
	view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));

	glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1000.0f / 800.0f, 0.1f, 100.0f);

	shaderProgram.Use();
	glUniform1i(glGetUniformLocation(shaderProgram.ID(), "ourTexture"), 0);

	GLint modelLoc = glGetUniformLocation(shaderProgram.ID(), "model");
	GLint viewLoc = glGetUniformLocation(shaderProgram.ID(), "view");
	GLint projLoc = glGetUniformLocation(shaderProgram.ID(), "projection");

	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
	glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	while (!glfwWindowShouldClose(window))
	{
		// Clear both color and depth buffers every frame
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		shaderProgram.Use();

		glm::mat4 model = glm::mat4(1.0f);
		model = glm::rotate(model, (float)glfwGetTime() * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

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