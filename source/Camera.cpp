#include "Camera.h"
#include "Data.h"

void Camera::mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
	Camera* cam = static_cast<Camera*>(glfwGetWindowUserPointer(window));
	if (!cam) return;

	if (cam->firstMouse)
	{
		cam->lastX = xpos;
		cam->lastY = ypos;
		cam->firstMouse = false;
	}

	float xoffset = xpos - cam->lastX;
	float yoffset = cam->lastY - ypos;
	cam->lastX = xpos;
	cam->lastY = ypos;

	float sensitivity = 0.1f;
	xoffset *= sensitivity;
	yoffset *= sensitivity;

	cam->yaw += xoffset;
	cam->pitch += yoffset;

	if (cam->pitch > 89.0f)
		cam->pitch = 89.0f;
	if (cam->pitch < -89.0f)
		cam->pitch = -89.0f;

	glm::vec3 direction;
	direction.x = cos(glm::radians(cam->yaw)) * cos(glm::radians(cam->pitch));
	direction.y = sin(glm::radians(cam->pitch));
	direction.z = sin(glm::radians(cam->yaw)) * cos(glm::radians(cam->pitch));
	cam->cameraFront = glm::normalize(direction);
}

void Camera::Create()
{
	firstMouse = true;
	yaw = -90.0f;
	pitch = 0.0f;
	lastX = 500.0f;
	lastY = 400.0f;

	projection = glm::perspective(glm::radians(45.0f), 1000.0f / 800.0f, 0.1f, 100.0f);
	view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
	model = glm::mat4(1.0f);
}

void Camera::Use()
{
	float currentFrame = glfwGetTime();
	deltaTime = currentFrame - lastFrame;
	lastFrame = currentFrame;

	glm::vec3 flatFront = glm::normalize(glm::vec3(cameraFront.x, 0.0f, cameraFront.z));

	float cameraSpeed = 2.5f * deltaTime;
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		cameraPos += cameraSpeed * flatFront;
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		cameraPos -= cameraSpeed * flatFront;
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		cameraPos -= glm::normalize(glm::cross(flatFront, cameraUp)) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		cameraPos += glm::normalize(glm::cross(flatFront, cameraUp)) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);

	view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
}