// エネミーークラス定実装 (enemy.cpp)
#include "manager.h"
#include "renderer.h"
#include "cube.h"
#include "shader.h"
#include "enemy.h"
#include "input.h"
#include "modelRenderer.h"
#include "shadow.h"

void Enemy::Init()
{
	AddComponent<Shader>()->Load("shader/vertexLightingVS.cso", "shader/vertexLightingPS.cso");
	AddComponent<ModelRenderer>()->Load("asset/model/enemy.obj");
	AddComponent<Shadow>()->SetSize(1.5f);
	SetPosition(DirectX::XMFLOAT3(5, 0.01f, 0));
	SetScale(DirectX::XMFLOAT3(-1,1,-1));
}




void Enemy::Update()
{
	
}
