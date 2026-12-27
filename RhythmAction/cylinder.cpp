// Cylinderオブジェクト [cylinder.cpp]
#include "cylinder.h"
#include "shader.h"
#include "modelRenderer.h"
#include "shadow.h"
#include "meshField.h"
#include "scene.h"
#include "manager.h"

void Cylinder::Init()
{
	AddComponent<Shader>()->Load("shader/vertexLightingVS.cso", "shader/vertexLightingPS.cso");
	AddComponent<ModelRenderer>()->Load("asset/model/cylinder.obj");
	AddComponent<Shadow>()->SetSize(5.0f);
}

void Cylinder::Update()
{
	Scene* scene = Manager::GetScene();
	MeshField* meshField =
		scene->GetGameObject<MeshField>();

	// 接地
	float groundHeight = meshField->GetHeight(m_Position);

	m_Position.y = groundHeight;

}
