#ifndef __GameObject_H__
#define __GameObject_H__

class Game;
class Mesh;

class GameObject
{
protected:
    Game* m_pGame;
    Mesh* m_pMesh;
    fw::ShaderProgram* m_pShader;
    GLuint m_TextureID;
    fw::vec2 m_Position;

	float m_Height;
	float m_Width;

public:
    GameObject(Game* pGame, Mesh* pMesh, fw::ShaderProgram* pShader, GLuint textureID, fw::vec2 position);
    ~GameObject();

    fw::vec2 GetPosition() { return m_Position; }

    void SetPosition(fw::vec2 pos) { m_Position = pos; }
	void SetDimensions(float h, float w);
	fw::vec2 GetDimensions();

    virtual void Update(float deltaTime);
    virtual void Draw(class Camera* pCamera);

    virtual bool IsColliding(GameObject* pOtherGameObject);
    virtual void OnCollision(GameObject* pOtherGameObject);
};

#endif //__GameObject_H__
