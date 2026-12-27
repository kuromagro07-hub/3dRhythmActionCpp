// camera.cpp━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
// 2026/12/19 fix:公転カメラ
// ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

#include "manager.h"
#include "renderer.h"
#include "camera.h"
#include "player.h"
#include "input.h"

void Camera::Init()
{
	m_Position = DirectX::XMFLOAT3( 0.0f, 5.0f, -10.0f );
	m_Target = DirectX::XMFLOAT3( 0.0f, 0.0f, 0.0f );

	m_OffsetPosition		= DirectX::XMFLOAT3(-4.0f, -4.0f, -4.0f);
	m_OffsetDirection		= DirectX::XMFLOAT3(0.0f, 3.0f, 0.0f);
	m_OffsetDirectionTarget = DirectX::XMFLOAT3(0.0f, 1.5f, 0.0f);
}

void Camera::Update()
{
	Scene* scene = Manager::GetScene();
	Player* player = scene->GetGameObject<Player>();
	DirectX::XMFLOAT3 pos = player->GetPosition();
	
	
	//// (debug)矢印キー
	if (Input::GetKeyPress(KeyCode::RIGHT))
		m_Yaw += DirectX::XMConvertToRadians(1.0f);
	if (Input::GetKeyPress(KeyCode::LEFT))
		m_Yaw += -DirectX::XMConvertToRadians(1.0f);

	DirectX::XMFLOAT3 fwd = GetForward();

	// 公転カメラ
	m_Position.x = pos.x + cosf(m_Yaw) * m_Distance;
	m_Position.y = pos.y * fwd.y + m_OffsetDirection.y;
	m_Position.z = pos.z + sinf(m_Yaw) * m_Distance;

	m_Target.x = pos.x + fwd.x;
	m_Target.y = pos.y + fwd.y + m_OffsetDirectionTarget.y;
	m_Target.z = pos.z + fwd.z;

	// R:モード切替
	if (Input::GetKeyTrigger('R'))
	{
		m_mode = (m_mode + 1) % 3;
	}

	//switch (m_mode)
	//{
	//case 1:	//1人称カメラ
	//	// 注視点 ---
	//	//m_Position.x = pos.x ;
	//	//m_Position.y = pos.y + 1.0f;
	//	//m_Position.z = pos.z;

	//	//m_Target.x = pos.x + fwd.x;
	//	//m_Target.y = pos.y + fwd.y + 1.0f;
	//	//m_Target.z = pos.z + fwd.z;


	//	break;
	//case 0:	//3人称カメラ
	//	//注視点()
	//	m_Position.x = pos.x - 4.0f * fwd.x;
	//	m_Position.y = pos.y - 4.0f * fwd.y + 3.0f;
	//	m_Position.z = pos.z - 4.0f * fwd.z;

	//	m_Target.x = pos.x + fwd.x;
	//	m_Target.y = pos.y + fwd.y + 1.5f;
	//	m_Target.z = pos.z + fwd.z;
	//	break;
	//default://+a
	//	Init();
	//	break;
	//}
}

void Camera::Draw()
{
	//ビューマトリクス設定
	DirectX::XMFLOAT3 up = DirectX::XMFLOAT3(0.0f, 1.0f, 0.0f);
	DirectX::XMStoreFloat4x4(&m_ViewMatrix,
		DirectX::XMMatrixLookAtLH(XMLoadFloat3(&m_Position),
			XMLoadFloat3(&m_Target), XMLoadFloat3(&up))
	);

	Renderer::SetViewMatrix(&m_ViewMatrix);


	//プロジェクションマトリクス設定
	DirectX::XMFLOAT4X4 projectionMatrix;
	DirectX::XMStoreFloat4x4(&projectionMatrix,
		DirectX::XMMatrixPerspectiveFovLH(DirectX::XMConvertToRadians(60),
			(float)SCREEN_WIDTH / SCREEN_HEIGHT, 1.0f, 1000.0f)
	);

	Renderer::SetProjectionMatrix(&projectionMatrix);
}



