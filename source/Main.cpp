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
	// Initializations
	Window gameWindow;
	Shader lightingShader;
	Shader lightCubeShader;
	Camera camera;

	// Window creation
	gameWindow.Create(1000, 800, "The Office FPS");

	// Cube mesh (shared by both scene objects and the light cube)
	Mesh cubeMesh;
	cubeMesh.Create(vertices, sizeof(vertices), 36);

	// Logo texture init
	Texture logoTexture;
	logoTexture.Create("assets/logo.png");

	// Scene objects (only actual world objects, not the light source)
	std::vector<RenderObjects> sceneObjects = {
		{ &cubeMesh, &logoTexture, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } }
	};

	// Input setup
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetWindowUserPointer(window, &camera);
	glfwSetCursorPosCallback(window, Camera::mouse_callback);
	// 1. Object lighting shader (uses BasicLight.frag)
	std::string litVert = lightingShader.get_file_contents("shader/BasicLight.vert");
	std::string litFrag = lightingShader.get_file_contents("shader/BasicLight.frag");
	lightingShader.Create(litVert.c_str(), litFrag.c_str());

	// 2. Light source cube shader (must use LightSource.frag)
	std::string lightCubeFrag = lightCubeShader.get_file_contents("shader/LightSource.frag");
	lightCubeShader.Create(litVert.c_str(), lightCubeFrag.c_str());

	camera.Create();

	lightingShader.Use();
	lightingShader.SetVec3("objectColor", glm::vec3(1.0f, 0.5f, 0.31f));
	lightingShader.SetVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
	lightingShader.SetVec3("lightPos", lightPos); // Must be set on lightingShader, not lightCubeShader
	lightingShader.SetMat4("projection", camera.projection);

	lightCubeShader.Use();
	lightCubeShader.SetMat4("projection", camera.projection);

	glClearColor(0.0f, 0.0f, 0.1f, 1.0f);
	while (!glfwWindowShouldClose(window))
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		camera.Use();

		// Pass 1: Render scene objects using the lighting shader
		lightingShader.Use();
		lightingShader.SetMat4("view", camera.view);

		for (const RenderObjects& obj : sceneObjects)
		{
			if (!obj.mesh) continue;

			if (obj.texture)
				obj.texture->Use();

			lightingShader.SetMat4("model", obj.GetModelMatrix());
			obj.mesh->Draw();
		}

		// Pass 2: Render the white light source cube at lightPos
		lightCubeShader.Use();
		lightCubeShader.SetMat4("view", camera.view);

		glm::mat4 lightModel = glm::mat4(1.0f);
		lightModel = glm::translate(lightModel, lightPos);
		lightModel = glm::scale(lightModel, glm::vec3(0.2f));
		lightCubeShader.SetMat4("model", lightModel);

		cubeMesh.Draw();

		gameWindow.Use();
	}

	cubeMesh.Delete();
	logoTexture.Delete();
	lightingShader.Destroy();
	lightCubeShader.Destroy();
	gameWindow.Delete();

	return 0;
}