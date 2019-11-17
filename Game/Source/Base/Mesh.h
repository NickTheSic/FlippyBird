#ifndef __Mesh_H__
#define __Mesh_H__

#include "VertexFormat.h"

class fw::ShaderProgram;
class Camera;

class Mesh
{
protected:
    GLuint m_VBO;
    unsigned int m_NumVerts;
    GLenum m_PrimitiveType;

public:
    Mesh();
    ~Mesh();

    void Init(VertexFormat* pVerts, unsigned int numVerts, GLenum primitiveType);
    void Draw(Camera* pCamera, fw::ShaderProgram* pShader, fw::vec2 pos, GLuint textureID);

    void GenerateTriangle();
    void GenerateCircle();

	void MakePlayerMesh(float h, float w);
	void MakePipeMesh(float h, float w, bool flipped);
	void MakeParallaxMesh(float h, float w, float xRepeat);
	void MakeSquare(float h, float w, float x, float i);

};

#endif //__Mesh_H__
