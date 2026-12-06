#pragma once

#include <iostream>
#include "glad/glad/glad.h"

class Texture
{
public:
	void Create(const char* path);
	void Use();
	void Delete();
private:
	GLuint texture;
	int width, height, nrChannels;
};