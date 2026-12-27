// Tankオブジェクト [tank.cpp]
#include "tank.h"

#include "shader.h"
#include "modelRenderer.h"
#include "shadow.h"

#include "manager.h"
#include "meshField.h"
#include "bullet.h"
#include "player.h"

void Tank::Init()
{
	AddComponent<Shader>()->Load("shader/vertexLightingVS.cso", "shader/vertexLightingPS.cso");
	AddComponent<ModelRenderer>()->Load("asset/model/tank1.obj");
	AddComponent<Shadow>()->SetSize(3.0f);

	m_Child = AddChild<GameObject>();
	m_Child->AddComponent<Shader>()->Load("shader/vertexLightingVS.cso", "shader/vertexLightingPS.cso");
	m_Child->AddComponent<ModelRenderer>()->Load("asset/model/tank2.obj");

	m_GrandChild = m_Child->AddChild<GameObject>();
	m_GrandChild->AddComponent<Shader>()->Load("shader/vertexLightingVS.cso", "shader/vertexLightingPS.cso");
	m_GrandChild->AddComponent<ModelRenderer>()->Load("asset/model/tank3.obj");
	m_GrandChild->SetPosition(DirectX::XMFLOAT3(0.0, 1.5f, -1.0f));
	m_GrandChild->SetRotation(DirectX::XMFLOAT3(DirectX::XMConvertToRadians(15), 0.0f, 0.0f));
}

void Tank::Update()
{
	// 移動、回頭
	if (m_BulletTime >= 0.0f)
	{
		m_MoveTime += 1.0f / 60.0f;
		m_Position.z += cosf(m_MoveTime) * 0.1f;

		DirectX::XMFLOAT3 rotation = m_Child->GetRotation();
		rotation.y += DirectX::XMConvertToRadians(1);
		m_Child->SetRotation(rotation);
	}

	Scene* scene = Manager::GetScene();
	MeshField* meshField =
		scene->GetGameObject<MeshField>();

	// 接地
	float groundHeight = meshField->GetHeight(m_Position);


	m_Position.y = groundHeight;

	// 弾発射
	m_BulletTime += 1.0f / 60.0f;

	if (m_BulletTime > 1.0f)
	{
		m_BulletTime -= 1.5f;

		// 孫のワールドマトリックス
		DirectX::XMFLOAT3 rot = m_GrandChild->GetRotation();
		DirectX::XMFLOAT3 pos = m_GrandChild->GetPosition();
		DirectX::XMMATRIX mtxWorld = DirectX::XMMatrixRotationRollPitchYaw(rot.x, rot.y, rot.z)
			* DirectX::XMMatrixTranslation(pos.x, pos.y, pos.z);
		// 孫のワールドマトリックス *= 子のワールドマトリックス
		rot = m_Child->GetRotation();
		pos = m_Child->GetPosition();
		mtxWorld *= DirectX::XMMatrixRotationRollPitchYaw(rot.x, rot.y, rot.z)
			* DirectX::XMMatrixTranslation(pos.x, pos.y, pos.z);
		// 孫のワールドマトリックス *= 親のワールドマトリックス
		mtxWorld *= DirectX::XMMatrixRotationRollPitchYaw(m_Rotation.x, m_Rotation.y, m_Rotation.z)
			* DirectX::XMMatrixTranslation(m_Position.x, m_Position.y, m_Position.z);
		// 孫モデルの銃口座標(0,0,-1)をワールド変換
		DirectX::XMStoreFloat3(&pos,
			DirectX::XMVector3TransformCoord(
				DirectX::XMVectorSet(0.0f, 0.0f, -1.0f, 1.0f),
				mtxWorld));
		// 孫モデルの銃口方向を取得(*速さ(0.5)*前後反転(-1))
		DirectX::XMFLOAT4X4 world;
		DirectX::XMStoreFloat4x4(&world, mtxWorld);
		DirectX::XMFLOAT3 forward;
		forward.x = world._31 * -0.5f;
		forward.y = world._32 * -0.5f;
		forward.z = world._33 * -0.5f;
		// 弾を生成、発射
		Scene* scene = Manager::GetScene();
		Bullet* bullet = scene->AddGameObject<Bullet>();

		bullet->SetPosition(pos);
		bullet->SetVelocity(forward);
	}


}
