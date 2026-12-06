#pragma once

#include "glad/glad/glad.h"

class Mesh
{
public:
	void Create(const float* vertexData, size_t sizeInBytes, GLsizei count);
	void Draw() const;
	void Delete();

	GLuint GetVBO() const { return vbo; }
	GLuint GetVAO() const { return vao; }
private:
	GLuint vao;
	GLuint vbo;
	GLsizei vertexCount;
};