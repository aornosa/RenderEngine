#pragma once
#include "class_texture.h"
#include <string>

class Material
{
private:
	std::string name;
	Texture tex;

public:
	Material() {}
	~Material() {}
};

