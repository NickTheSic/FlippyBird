#pragma once
#include "GamePCH.h"
#include "Base/Mesh.h"
#include "GameObjects/GameObject.h"

class UI
{
public:

	UI(GLuint tex, fw::ShaderProgram* s)
	{
		Score = 0;
		sp = s;
		m_Texture = tex;
		for (int i = 0; i < 10; i++)
		{
			float meshEndCoord = (float)(((1.f + i) / 10.f));
			float meshStartCoord = (float)(((1.f *i) / 10.f));
			m_Meshes.push_back(new Mesh());
			m_Meshes.at(i)->MakeSquare(6.f, 4.f, meshEndCoord, meshStartCoord);
		}
	}

	~UI()
	{
		for (Mesh* m : m_Meshes)
		{
			delete m;
			m = nullptr;
		}
		m_Meshes.clear();
	}

	void SetScore(int score)
	{
		Score = score;
	}

	void Draw(Camera* cam)
	{
		//int index = 0;
		//for (Mesh* m : m_Meshes)
		//{
		//	index++;
		//	m->Draw(cam, sp, fw::vec2(index*3, 0), m_Texture);
		//}
		float ones = Score % 10;
		float tenth = (Score / 10) % 10;
		float hundreth = (Score / 100) % 10;

		m_Meshes.at(hundreth)->Draw(cam, sp, fw::vec2(7,0), m_Texture);
		m_Meshes.at(tenth)->Draw(cam, sp, fw::vec2(11,0), m_Texture);
		m_Meshes.at(ones)->Draw(cam, sp, fw::vec2(15,0), m_Texture);
	}

private:
	std::vector<Mesh*> m_Meshes;
	GLuint m_Texture;
	fw::ShaderProgram* sp;
	int Score;
};