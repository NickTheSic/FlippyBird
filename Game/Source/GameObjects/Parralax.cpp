#include "GamePCH.h"
#include "Parralax.h"

Parralax::Parralax(Game* pGame, Mesh* pMesh, fw::ShaderProgram* pShader, GLuint textureID, fw::vec2 position) : GameObject(pGame, pMesh, pShader, textureID, position)
{
	speed = 35;
	offdist = 100;
	jumpdist = 100;
}

Parralax::~Parralax()
{

}

void Parralax::Update(float delta)
{
	fw::vec2 pos = GetPosition();
	pos.x -= speed * delta;

	if (pos.x < -offdist) pos.x += jumpdist;

	SetPosition(pos);
}

void Parralax::SetSpeed(float s)
{
	speed = s;
}

float Parralax::GetSpeed()
{
	return speed;
}

void Parralax::SetOffScreenDis(float d, float j)
{
	offdist = d;
	jumpdist = j;
}
