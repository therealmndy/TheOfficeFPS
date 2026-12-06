#pragma once

#include <iostream>
#include "glad/glad/glad.h"
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

class Shader
{
public:
	std::string get_file_contents(const char* filename);

	void Create(const char* vertexShaderPath, const char* fragmentShaderPath);
	void Use();
	void Destroy();

	void SetMat4(const std::string& name, const glm::mat4& matrix);
	void SetVec3(const std::string& name, const glm::vec3& vector);
	void SetInt(const std::string& name, int value);

	GLuint ID()
	{
		return shaderProgram;
	}
private:
	GLint GetUniformLocation(const std::string& name);

	GLuint vertexShader;
	GLuint fragmentShader;
	GLuint shaderProgram;

	std::unordered_map<std::string, GLint> uniformCache;
};