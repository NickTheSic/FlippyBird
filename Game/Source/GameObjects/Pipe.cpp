#include "GamePCH.h"
#include "Pipe.h"

Pipe::Pipe(Game* pGame, Mesh* pMesh, fw::ShaderProgram* pShader, GLuint textureID, fw::vec2 position) : Parralax(pGame, pMesh, pShader, textureID, position)
{
	bCanReset = false;
}

Pipe::~Pipe()
{

}

void Pipe::Reset()
{
	bCanReset = false;
	fw::vec2 pos = GetPosition();
	pos.x += jumpdist;
	SetPosition(pos);
}

void Pipe::Update(float delta)
{
	//Parralax::Update(delta);
	fw::vec2 pos = GetPosition();
	pos.x -= speed * delta;

	if (pos.x < -offdist) bCanReset = true;

	SetPosition(pos);
}
