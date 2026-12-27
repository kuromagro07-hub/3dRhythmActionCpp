// ’eƒNƒ‰ƒX’èŽÀ‘• (bullet.cpp)
#include "manager.h"
#include "shader.h"
#include "bullet.h"
#include "input.h"
#include "modelRenderer.h"
#include "player.h"
#include "input.h"
#include "shadow.h"
#include "manager.h"
#include "enemy.h"
#include "explosion.h"
#include "score.h"

void Bullet::Load()
{
	ModelRenderer::Preload("asset/model/bullet.obj");
}

void Bullet::Unload()
{
	ModelRenderer::UnloadAll();
}

void Bullet::Init()
{
	AddComponent<Shader>()->Load("shader/vertexLightingVS.cso", "shader/vertexLightingPS.cso");
	AddComponent<ModelRenderer>()->Load("asset/model/bullet.obj");
	AddComponent<Shadow>();
	AddComponent<Shadow>()->SetSize(1.5f);
}

void Bullet::Update()
{
	m_Position.x += m_Verocity.x;
	m_Position.y += m_Verocity.y;
	m_Position.z += m_Verocity.z;

	float length;
	DirectX::XMStoreFloat(&length,
		DirectX::XMVector3LengthSq(
			DirectX::XMLoadFloat3(&m_Position))
		);

	if (length > 100.0f * 100.0f)
	{
		SetDestroy();
		return;
	}

	//“–‚½‚è”»’è
	Scene* scene = Manager::GetScene();
	std::vector<Enemy*> enemyList = scene->GetGameObjects<Enemy>();
	for (Enemy* enemy : enemyList)
	{
		DirectX::XMFLOAT3 pos = enemy->GetPosition();
		DirectX::XMFLOAT3 dir;
		dir.x = pos.x - m_Position.x;
		dir.y = pos.y - m_Position.y;
		dir.z = pos.z - m_Position.z;
		DirectX::XMStoreFloat(&length,
			DirectX::XMVector3LengthSq(
			DirectX::XMLoadFloat3(&dir)));
		const float RADIUS = 1.0f + 0.5f;
		if (length < RADIUS * RADIUS)
		{
			Explosion* exp = scene->AddGameObject<Explosion>();
			exp->SetPosition(m_Position);

			Score* score = scene->GetGameObject<Score>();
			score->AddCount(10);

			enemy->SetDestroy();
			SetDestroy();
			return;
		}
	}

}
