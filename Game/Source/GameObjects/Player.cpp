#include "GamePCH.h"

#include "Game.h"
#include "Base/Mesh.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Ball.h"
#include "GameObjects/Player.h"
#include "GameObjects/PlayerController.h"

using namespace fw;

Player::Player(Game* pGame, Mesh* pMesh, fw::ShaderProgram* pShader, GLuint textureID, fw::vec2 position, int playerNum, PlayerController* pController)
: GameObject( pGame, pMesh, pShader, textureID, position )
, m_PlayerNumber( playerNum )
, m_pController( pController )
{
	Gravity = 0.f;
}
    
Player::~Player()
{
}

bool Player::IsColliding(GameObject* pOtherGameObject)
{
	vec2 opos = pOtherGameObject->GetPosition();
	vec2 osize = pOtherGameObject->GetDimensions();

	vec2 ppos = GetPosition();
	vec2 psize = GetDimensions();
	int b = 0;
	if (ppos.x + psize.x > opos.x && ppos.x + psize.x < opos.x + osize.x && ppos.y + psize.y > opos.y && ppos.y + psize.y < opos.y + osize.y||
		ppos.x + psize.x > opos.x && ppos.x + psize.x < opos.x + psize.x && ppos.y < opos.y + osize.y && ppos.y > opos.y ||
		ppos.x < opos.x + osize.x && ppos.x > opos.x && ppos.y < opos.y + osize.y && ppos.y > opos.y ||
		ppos.x < opos.x + osize.x && ppos.x > opos.x && ppos.y + psize.y > opos.y && ppos.y + psize.y < opos.y + osize.y)
			return true;

	return false;
}

void Player::OnCollision(GameObject* pOtherGameObject)
{
	m_pGame->Reset();
}

void Player::Update(float deltaTime)
{
    //GameObject::Update( deltaTime, pFramework );

	Gravity -= 70 * deltaTime;
    vec2 dir( 0, 0 );

	if (m_pController->m_Up)
	{
		m_pController->m_Up = false;
		Gravity = 35;
	}
        dir.y = 1;

    m_Position += dir * Gravity * deltaTime;

    // Get the world width and height
    float worldWidth = m_pGame->GetWorldWidth();
    float worldHeight = m_pGame->GetWorldHeight();

    Clamp( m_Position.x, 0.0f, worldWidth );
    Clamp( m_Position.y, 0.0f, worldHeight );
}
