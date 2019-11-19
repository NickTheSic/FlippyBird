#include "GamePCH.h"

#include "Game.h"
#include "Base/Mesh.h"
#include "GameObjects/GameObject.h"
#include "GameObjects/Ball.h"
#include "GameObjects/Camera.h"
#include "GameObjects/Parralax.h"
#include "GameObjects/Pipe.h"
#include "GameObjects/Player.h"
#include "GameObjects/PlayerController.h"
#include "UI.h"

#include <fstream>

using namespace fw;

Game::Game(Framework* pFramework)
: GameCore( pFramework )
{
    m_pImGuiManager = nullptr;

	Score = 0;

    m_pShaderColor = nullptr;
    m_pShaderTexture = nullptr;
	m_pBGMesh = nullptr;
	m_GroundMesh = nullptr;

	m_BG = nullptr;
	m_BGTexture = 0;

	m_Ground = nullptr;
	m_GroundTexture = 0;

	m_PipeMesh = nullptr;
	m_PipeMeshF = nullptr;
	m_PipeTexture = 0;

    m_pPlayer = nullptr;
    m_pCamera = nullptr;

	m_UI = nullptr;

    m_pController = new PlayerController();
}

Game::~Game()
{
	Save();
    delete m_pController;
	delete m_UI;
    delete m_pPlayer;
	delete m_Ground;
	delete m_BG;
    delete m_pCamera;

	for (Pipe* p : m_vPipes)
	{
		delete p;
		p = nullptr;
	}
	m_vPipes.clear();

    glDeleteTextures( 1, &m_BGTexture );
	glDeleteTextures(1, &m_GroundTexture);
	glDeleteTextures(1, &m_PipeTexture);
	glDeleteTextures(1, &m_Bird);

    delete m_pBGMesh;
    delete m_GroundMesh;
	delete m_PipeMesh;
	delete m_PipeMeshF;
	delete m_pPlayerMesh;

    delete m_pShaderColor;
    delete m_pShaderTexture;

    delete m_pImGuiManager;
}

void Game::Init()
{
    glEnable( GL_BLEND );
    glBlendFunc( GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA );

    m_pImGuiManager = new ImGuiManager();
    m_pImGuiManager->Init();

    // Turn on v-sync.
    wglSwapInterval( 1 );

    // Create our shaders.
    m_pShaderColor = new ShaderProgram( "Data/Shaders/basic.vert", "Data/Shaders/basic.frag" );
    m_pShaderTexture = new ShaderProgram( "Data/Shaders/texture.vert", "Data/Shaders/texture.frag" );

    // Create our meshes.
	m_pBGMesh = new Mesh();
	m_pBGMesh->MakeParallaxMesh(100, 200, 2);

	m_GroundMesh = new Mesh();
	m_GroundMesh->MakeParallaxMesh(5.f, 200.f, 30);
	
    // Load our textures.
	m_BGTexture = LoadTexture("Data/Textures/bg.png");
	m_GroundTexture = LoadTexture("Data/Textures/Ground.png");
	m_PipeTexture = LoadTexture("Data/Textures/pipe.png");
	m_Bird = LoadTexture("Data/Textures/bird.png");

	m_pPlayerMesh = new Mesh();
	m_pPlayerMesh->MakePlayerMesh(5,6);
		 
    // Create our GameObjects.
    m_pPlayer = new Player( this, m_pPlayerMesh, m_pShaderTexture, m_Bird, vec2( 0,0 ), 0, m_pController );
	m_pPlayer->SetDimensions(4.5f, 5.f); ///A Little Smaller to make close calls
    m_pCamera = new Camera( this, vec2( 50, 50 ), vec2( 1/(GetWorldWidth()/2), 1/(GetWorldHeight()/2) ) );

	m_BG = new Parralax(this, m_pBGMesh, m_pShaderTexture, m_BGTexture, vec2(0,0));
	m_Ground = new Parralax(this, m_GroundMesh, m_pShaderTexture, m_GroundTexture, vec2(0, 0));
	m_Ground->SetSpeed(50);


	m_PipeMesh = new Mesh();
	m_PipeMesh->MakePipeMesh(65, 15, false);

	m_PipeMeshF = new Mesh();
	m_PipeMeshF->MakePipeMesh(65, 15, true);

	m_vPipes.push_back(new Pipe(this, m_PipeMesh, m_pShaderTexture, m_PipeTexture, vec2(0, 0)));
	m_vPipes.at(0)->SetOffScreenDis(20, 120);
	m_vPipes.at(0)->SetDimensions(65, 15);
	m_vPipes.push_back(new Pipe(this, m_PipeMeshF, m_pShaderTexture, m_PipeTexture, vec2(0, 0)));
	m_vPipes.at(1)->SetOffScreenDis(20, 120);
	m_vPipes.at(1)->SetDimensions(65, 15);
	m_vPipes.push_back(new Pipe(this, m_PipeMesh, m_pShaderTexture, m_PipeTexture, vec2(0, 0)));
	m_vPipes.at(2)->SetOffScreenDis(20, 120);
	m_vPipes.at(2)->SetDimensions(65, 15);
	m_vPipes.push_back(new Pipe(this, m_PipeMeshF, m_pShaderTexture, m_PipeTexture, vec2(0, 0)));
	m_vPipes.at(3)->SetOffScreenDis(20, 120);
	m_vPipes.at(3)->SetDimensions(65, 15);

	m_Font12 = LoadTexture("Data/Textures/Font12.png");
	m_UI = new UI(m_Font12, m_pShaderTexture);
	Load();
	Reset();

}

void Game::OnEvent(Event* pEvent)
{
    m_pController->OnEvent( pEvent );
}

void Game::Update(float deltaTime)
{
    m_pImGuiManager->StartFrame( (float)m_pFramework->GetWindowWidth(), (float)m_pFramework->GetWindowHeight(), deltaTime );

    if( m_pFramework->IsKeyDown( VK_F1 ) )
        wglSwapInterval( 0 );
    if( m_pFramework->IsKeyDown( VK_F2 ) )
        wglSwapInterval( 1 );

    m_pPlayer->Update( deltaTime );
    m_pCamera->Update( deltaTime );
	m_BG->Update(deltaTime);
	m_Ground->Update(deltaTime);

	for (int i = 0; i < m_vPipes.size(); i++)
	{
		m_vPipes.at(i)->Update(deltaTime);

		if (i % 2 == 0)
		{
			if (m_vPipes[i]->GetPosition().x < m_pPlayer->GetPosition().x + 0.7f && m_vPipes[i]->GetPosition().x > m_pPlayer->GetPosition().x)
			{
				Score++;
				m_UI->SetScore(Score);
			}
		}

		if (m_vPipes.at(i)->bCanReset)
		{
			float s = m_vPipes.at(i)->GetSpeed() + 0.2f;
			if (i % 2 == 0)
			{
				float y = fw::RandomFloat(-25, 0);
				m_vPipes[i]->SetPosition(vec2(0, y));
				y += 90; //A Nice amount of space
				m_vPipes[i + 1]->SetPosition(vec2(0, y));
				m_vPipes.at(i)->Reset();
				m_vPipes.at(i + 1)->Reset();
				m_vPipes.at(i)->SetSpeed(s);
				m_vPipes.at(i + 1)->SetSpeed(s);
			}

			if (i % 2 == 1)
			{
				float y = fw::RandomFloat(65, 90);
				m_vPipes[i]->SetPosition(vec2(0, y));
				y -= 90; //A Nice amount of space
				m_vPipes[i -1]->SetPosition(vec2(0, y));
				m_vPipes.at(i)->Reset();
				m_vPipes.at(i - 1)->Reset();
				m_vPipes.at(i)->SetSpeed(s);
				m_vPipes.at(i - 1)->SetSpeed(s);
			}
		}
	}


	if (Score > HighScore)
	{
		HighScore = Score;
		m_UI->SetHighscore(HighScore);
	}

    CheckForCollisions();
}

void Game::Reset()
{
	Save();
	float y1 = RandomFloat(-25, 0);
	float y2 = RandomFloat(-25, 0);
	Score = 0;
	m_UI->SetScore(Score);
	m_vPipes.at(0)->SetPosition(vec2(100, y1));
	m_vPipes.at(1)->SetPosition(vec2(100, y1 + 90));
	m_vPipes.at(2)->SetPosition(vec2(165, y2));
	m_vPipes.at(3)->SetPosition(vec2(165, y2 + 90));
	for (Pipe* p : m_vPipes)
		p->SetSpeed(35);
	m_pPlayer->SetPosition(vec2(30, 50));
}

void Game::Draw()
{
    // Setup the values we will clear to, then actually clear the color and depth buffers.
    glClearColor( 0.0f, 0.0f, 0.4f, 0.0f ); // dark blue
    glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

    // Draw our game objects.
	m_BG->Draw(m_pCamera);
	m_Ground->Draw(m_pCamera);

	for (Pipe* p : m_vPipes)
	{
		p->Draw(m_pCamera);
	}

	m_pPlayer->Draw(m_pCamera);

	m_UI->Draw(m_pCamera);

    m_pImGuiManager->EndFrame();
}

void Game::CheckForCollisions()
{
	for (Pipe* p : m_vPipes)
	{
		if (m_pPlayer->IsColliding(p))
		{
			m_pPlayer->OnCollision(p);
		}
	}
    ///if( m_pBall->IsColliding( m_pPlayer ) )
    {
     //   m_pPlayer->OnCollision( m_pBall );
    ///    m_pBall->OnCollision( m_pPlayer );
    }
}


void Game::Save()
{
	std::ofstream ostream;
	ostream.open("Data/hscore.dat", std::ios::out | std::ios::binary);

	if (ostream.is_open() == true)
	{
		ostream.write((const char*)&HighScore, sizeof(HighScore));
		ostream.close();
	}
}

void Game::Load()
{
	std::ifstream istream;
	istream.open("Data/hscore.dat", std::ios::in | std::ios::binary);
	HighScore = 0;
	if (istream.is_open() == true)
	{
		istream.read((char*)&HighScore, sizeof(HighScore));
		istream.close();
	}
	m_UI->SetHighscore(HighScore);
}
