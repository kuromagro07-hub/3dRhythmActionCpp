// Player.cpp━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
// 2026/12/13 fix:アニメーション、モデル
// 2026/12/19 fix:カメラの向きにプレイヤーを対応させる
// ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

// include ==============================
#include "manager.h"
#include "input.h"
#include "modelRenderer.h"
#include "shader.h"
#include "shadow.h"
#include "audio.h"
#include "player.h"
#include "bullet.h"
#include "box.h"
#include "cylinder.h"
#include "goal.h"
#include "explosion.h"
#include "meshField.h"
#include "animationModel.h"
#include "tank.h"
#include "camera.h"

// define  ==============================
const float MOVESPEED = 0.1f;
const char* PLAYER_MODEL = "asset/model/player/Swordsman.fbx";
const char* ANIMATION_NAME[] = {
	"asset/model/player/Swordsman_Idle.fbx",
	"asset/model/player/walk_Front.fbx",
};


void Player::Init()
{
	//AddComponent<Shader>()->Load("shader/vertexLightingVS.cso", "shader/vertexLightingPS.cso");
	
	m_Model = AddComponent<AnimationModel>();
	m_Model->Load(PLAYER_MODEL);
	m_Model->LoadAnimation(ANIMATION_NAME[1], "Run");
	m_Model->LoadAnimation(ANIMATION_NAME[0], "Idle");

	SetScale(DirectX::XMFLOAT3(0.01f, 0.01f, 0.01f));
	AddComponent<Shadow>()->SetSize(1.5f);

	m_SE = AddComponent<Audio>();
	m_SE->Load("asset/audio/wan.wav");
}


void Player::Update()
{
	DirectX::XMFLOAT3 oldPos = m_Position;

	// 入力方向に進む
	Camera* pCamera = Manager::GetScene()->GetGameObject<Camera>();
	float yaw = pCamera->GetCameraDirection();
	
	float moveDirX = 0.0f;
	float moveDirZ = 0.0f;
	float speed = 0.0f;

	if (Input::GetKeyPress(KeyCode::A)) { moveDirX = -1.0f; speed = MOVESPEED; }
	if (Input::GetKeyPress(KeyCode::D)) { moveDirX = 1.0f; speed = MOVESPEED; }
	if (Input::GetKeyPress(KeyCode::W)) { moveDirZ = 1.0f; speed = MOVESPEED; }
	if (Input::GetKeyPress(KeyCode::S)) { moveDirZ = -1.0f; speed = MOVESPEED; }

		
	//	|| Input::GetKeyPress(KeyCode::D) ||
	//	Input::GetKeyPress(KeyCode::W) || Input::GetKeyPress(KeyCode::S))
	//{ speed = MOVESPEED; }


	//if (Input::GetKeyPress('A') || Input::GetKeyPress(VK_LEFT))
	//{
	//	m_Rotation.y -= 0.02f;
	//}
	//if (Input::GetKeyPress('D') || Input::GetKeyPress(VK_RIGHT))
	//{
	//	m_Rotation.y += 0.02f;
	//}

	// 移動方向に回転

	float inputAngle = atan2f(moveDirZ, moveDirX);

	float dir = yaw + inputAngle;

	m_Frame++;
	if (speed > 0.0f)
	{
		m_Position.x += -sinf(dir) * speed;
		m_Position.z += cosf(dir) * speed;

		m_Model->Update("Run", m_Frame, "Idle", m_Frame, m_BrendRate);
	}
	else
	{
		m_Model->Update("Idle", m_Frame);
		m_BrendRate = 1;
	}
	m_BrendRate -= 0.01f;
		
	//if (Input::GetKeyPress('W') || Input::GetKeyPress(VK_UP))
	//{
	//	m_Position.x += forward.x * 0.1f;
	//	m_Position.y += forward.y * 0.1f;
	//	m_Position.z += forward.z * 0.1f;
	//}
	//if (Input::GetKeyPress('S') || Input::GetKeyPress(VK_DOWN))
	//{
	//	m_Position.x -= forward.x * 0.1f;
	//	m_Position.y -= forward.y * 0.1f;
	//	m_Position.z -= forward.z * 0.1f;
	//}

	//if (Input::GetKeyPress('W') || Input::GetKeyPress(VK_UP)
	//	|| Input::GetKeyPress('S') || Input::GetKeyPress(VK_DOWN))
	//{
	//	m_Model->Update("Run", m_Frame, "Idle", m_Frame, m_BrendRate);
	//}
	//else
	//{
	//	m_Model->Update("Idle", m_Frame);
	//	m_BrendRate = 1;
	//}
	//m_BrendRate -= 0.01f;

	// ジャンプ
	if (Input::GetKeyTrigger('J'))
	{
		m_Velocity.y = 0.35f;
	}

	// 重力
	m_Velocity.y += -0.015f;

	// 抵抗
	m_Velocity.y -= m_Velocity.y * 0.01f;

	// 移動
	m_Position.x += m_Velocity.x;
	m_Position.y += m_Velocity.y;
	m_Position.z += m_Velocity.z;

	// 凸凹フィールド
	Scene* scene = Manager::GetScene();
	MeshField* meshField =
		scene->GetGameObject<MeshField>();

	// 接地
	float groundHeight = meshField->GetHeight(m_Position);

	// Cylinder Collision
	{
		std::vector<Cylinder*> cylinderList = scene->GetGameObjects<Cylinder>();
		for (Cylinder* cylinder : cylinderList)
		{
			DirectX::XMFLOAT3 pos = cylinder->GetPosition();
			DirectX::XMFLOAT3 scale = cylinder->GetScale();
			DirectX::XMFLOAT3 dir = DirectX::XMFLOAT3(m_Position.x - pos.x, 0.0f, m_Position.z - pos.z);
			float len;
			DirectX::XMStoreFloat(&len, DirectX::XMVector3Length(DirectX::XMLoadFloat3(&dir)));
			if (len < scale.x)
			{
				if (m_Position.y < pos.y + scale.y - 0.5f)
				{
					m_Position.x = oldPos.x;
					m_Position.z = oldPos.z;
				}
				else
				{
					groundHeight = pos.y + scale.y * 2.0f;

					
					//groundHeight = pos.y + scale.y;
				}
				break;
			}
		}
	}//C-end

	//Box  Collision
	{
		std::vector<Box*> boxList = scene->GetGameObjects<Box>();
		for (Box* box : boxList)
		{
			DirectX::XMFLOAT3 pos = box->GetPosition();
			DirectX::XMFLOAT3 scale = box->GetScale();
			if (pos.x - scale.x - 0.5f < m_Position.x &&
				m_Position.x < pos.x + scale.x + 0.5f &&
				pos.z - scale.z - 0.5f < m_Position.z &&
				m_Position.z < pos.z + scale.z + 0.5f)
			{
				if (m_Position.y < pos.y + scale.y * 2.0f - 0.5f)
				{
					m_Position.x = oldPos.x;
					m_Position.z = oldPos.z;
				}
				else
				{
					groundHeight = pos.y + scale.y * 2.0f;

				}
			}
		}
	}//B-end

	//Goal   Collision
	{
		Goal* goal = scene->GetGameObject<Goal>();
		if (goal)
		{
			DirectX::XMFLOAT3 pos = goal->GetPosition();
			DirectX::XMFLOAT3 scale = goal->GetScale();
			if (pos.x - scale.x - 0.5f < m_Position.x &&
				m_Position.x < pos.x + scale.x + 0.5f &&
				pos.y - scale.y - 0.5f < m_Position.y &&
				m_Position.y + 1.5f < pos.y + scale.y + 0.5f &&
				pos.z - scale.z - 0.5f < m_Position.z &&
				m_Position.z < pos.z + scale.z + 0.5f)
			{
				scene->AddGameObject<Explosion>()->SetPosition(pos);
				goal->SetDestroy();
			}
		}
	}//G-end

	if (m_Position.y < groundHeight && m_Velocity.y < 0.0f)
	{
		m_Position.y = groundHeight;
		
		m_Velocity.y = 0.0f;
	}

	// 弾発射
	//if (Input::GetKeyTrigger('K'))
	//{
	//	Scene* scene = Manager::GetScene();
	//	Bullet* bullet = scene->AddGameObject<Bullet>();
	//	const DirectX::XMFLOAT3 MUZZLE = DirectX::XMFLOAT3(0, 1, 0);
	//	bullet->SetPosition(DirectX::XMFLOAT3(
	//		m_Position.x + MUZZLE.x,
	//		m_Position.y + MUZZLE.y,
	//		m_Position.z + MUZZLE.z));
	//	const float SPEED = 0.5f;
	//	bullet->SetVelocity(DirectX::XMFLOAT3(
	//		forward.x * SPEED,
	//		forward.y * SPEED, 
	//		forward.z * SPEED));

	//	m_SE->Play(false);		//ループなし
	//}

	m_BrendRate -= 0.01f;
	if (m_BrendRate < 0)
	{
		m_BrendRate = 0;
	}
}
