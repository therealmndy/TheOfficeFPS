#pragma once

#include <iostream>
#include "glad/glad/glad.h"

class Texture
{
public:
	void Create();
	void Use();
	void Delete();
private:
	GLuint texture;
	int width, height, nrChannels;
};