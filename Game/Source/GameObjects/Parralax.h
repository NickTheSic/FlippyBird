#pragma once
#include "GameObject.h"
class Parralax : public GameObject
{
public:
	Parralax(Game* pGame, Mesh* pMesh, fw::ShaderProgram* pShader, GLuint textureID, fw::vec2 position);
	~Parralax();

	void Update(float delta) override;

	void SetSpeed(float s);
	float GetSpeed();
	void SetOffScreenDis(float d, float j = 100);

	float speed;
	float offdist;
	float jumpdist;
};

