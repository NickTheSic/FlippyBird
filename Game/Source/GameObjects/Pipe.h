#pragma once
#include "Parralax.h"
class Pipe : public Parralax
{
public:
	Pipe(Game* pGame, Mesh* pMesh, fw::ShaderProgram* pShader, GLuint textureID, fw::vec2 position);
	~Pipe();

	void Reset();
	void Update(float delta) override;

	bool bCanReset;
};

