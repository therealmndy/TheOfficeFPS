#include <iostream>
#include "glad/glad/glad.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "engine/Shader.h"
#include "engine/Texture.h"
#include "Data.h"
#include "engine/Camera.h"
#include "engine/Window.h"
#include "engine/Mesh.h"
#include "engine/RenderScene.h"

int main()
{
	//Initializations
	Window gameWindow = Window();
	Shader shaderProgram = Shader();
	Camera camera = Camera();

	//Window creation
	gameWindow.Create(1000, 800, "The Office FPS");

	//Cube Init
	Mesh cubeMesh;
	cubeMesh.Create(vertices, sizeof(vertices), 36);

	//Logo Texture Init
	Texture logoTexture;
	logoTexture.Create("assets/logo.png");

	std::vector<RenderObjects> sceneObjects = {
		// Floor slab (reuses cubeMesh, scaled wide and flat)
		{ &cubeMesh, &logoTexture,     { 0.0f, -1.0f,  0.0f }, { 0.0f,  0.0f, 0.0f }, { 10.0f, 0.2f, 10.0f } },
		// Crate 1
		{ &cubeMesh, &logoTexture, { 0.0f, -0.4f,  0.0f }, { 0.0f,  0.0f, 0.0f }, {  1.0f, 1.0f,  1.0f } },
		// Crate 2 (rotated and stacked slightly behind)
		{ &cubeMesh, &logoTexture, { 1.4f, -0.4f, -1.5f }, { 0.0f, 35.0f, 0.0f }, {  1.0f, 1.0f,  1.0f } }
	};

	//Input Code
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetWindowUserPointer(window, &camera);
	glfwSetCursorPosCallback(window, Camera::mouse_callback);

	//Shader Code
	std::string vertexShaderFile = shaderProgram.get_file_contents("shader/Shader.vert");
	std::string fragmentShaderFile = shaderProgram.get_file_contents("shader/Shader.frag");
	shaderProgram.Create(vertexShaderFile.c_str(), fragmentShaderFile.c_str());

	//Camera Code
	camera.Create();
	shaderProgram.Use();
	shaderProgram.SetMat4("view", camera.view);
	shaderProgram.SetMat4("projection", camera.projection);
	glm::mat4 model = glm::mat4(1.0f);

	glClearColor(0.0f, 0.0f, 0.1f, 1.0f);
	while (!glfwWindowShouldClose(window))
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		shaderProgram.Use();
		camera.Use();
		shaderProgram.SetMat4("view", camera.view);

		for (const RenderObjects& obj : sceneObjects)
		{
			if (!obj.mesh || !obj.texture) continue;

			obj.texture->Use();
			glm::mat4 model = obj.GetModelMatrix();
			shaderProgram.SetMat4("model", model);
			obj.mesh->Draw();
		}

		gameWindow.Use();
	}

	shaderProgram.Destroy();
	gameWindow.Delete();

	return 0;
}