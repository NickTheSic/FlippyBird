#ifndef __Game_H__
#define __Game_H__

class Ball;
class Camera;
class GameObject;
class ImGuiManager;
class Mesh;
class Player;
class PlayerController;
class Parralax;
class Pipe;
class UI;

class Game : public fw::GameCore
{
protected:
    ImGuiManager* m_pImGuiManager;

    fw::ShaderProgram* m_pShaderColor;
    fw::ShaderProgram* m_pShaderTexture;

	Mesh* m_pBGMesh;
	Mesh* m_GroundMesh;
	Mesh* m_PipeMesh;
	Mesh* m_PipeMeshF;
	Mesh* m_pPlayerMesh;

	GLuint m_Bird;
	GLuint m_BGTexture;
	GLuint m_GroundTexture;
	GLuint m_PipeTexture;

    Player* m_pPlayer;
    Camera* m_pCamera;
	Parralax* m_BG;
	Parralax* m_Ground;

	GLuint m_Font12;
	UI* m_UI;

	std::vector<Pipe*> m_vPipes;

    PlayerController* m_pController;

	int Score;
	int HighScore; //For constant score cuase I need a bonus

	void Save();
	void Load();

public:
    Game(fw::Framework* pFramework);
    virtual ~Game();

    virtual void Init() override;
    virtual void OnEvent(fw::Event* pEvent) override;
    virtual void Update(float deltaTime) override;
    virtual void Draw() override;

	void Reset();

    void CheckForCollisions();

    // Getters.
    float GetWorldWidth() { return 100.0f; }
    float GetWorldHeight() { return 100.0f; }
};

#endif //__Game_H__
