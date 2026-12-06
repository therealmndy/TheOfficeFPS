#pragma once

#include "glad/glad/glad.h"
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Camera
{
public:
	static void mouse_callback(GLFWwindow* window, double xpos, double ypos);

	void Create();
	void Use();

	glm::vec3 GetPosition() const { return cameraPos; }

	glm::mat4 projection;
	glm::mat4 view;
private:
	glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
	glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
	glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

	bool firstMouse;
	float yaw;
	float pitch;
	float lastX;
	float lastY;
};