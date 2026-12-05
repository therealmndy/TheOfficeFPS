#pragma once

#include <iostream>
#include "glad/glad/glad.h"

class Shader
{
public:
	std::string get_file_contents(const char* filename);

	void Create(const char* vertexShaderPath, const char* fragmentShaderPath);
	void Use();
	void Destroy();

	GLuint ID()
	{
		return shaderProgram;
	}

	GLint modelLoc;
	GLint viewLoc;
	GLint projLoc;
private:
	GLuint vertexShader;
	GLuint fragmentShader;
	GLuint shaderProgram;
};