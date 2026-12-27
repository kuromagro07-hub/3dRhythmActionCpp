#pragma once
#include "gameObject.h"


class Camera : public GameObject
{

private:
	GameObject* m_pPlayer{};

	DirectX::XMFLOAT3	m_Target{};
	DirectX::XMFLOAT4X4	m_ViewMatrix{};

	// 方向オフセット ----
	// 座標用
	DirectX::XMFLOAT3 m_OffsetPosition = {};
	DirectX::XMFLOAT3 m_OffsetDirection = {};	
	
	// 注視点用
	DirectX::XMFLOAT3 m_OffsetDirectionTarget = {};

	int m_mode = 0;	//　0：3人称　1：1人称　2：+a 
	float m_Distance = 4.0f;	// カメラ距離
	float m_Yaw = 0.0f;	// 回転した角度
public:

	void Init() override;
	void Update() override;
	void Draw() override;

	DirectX::XMFLOAT4X4 GetViewMatrix() { return m_ViewMatrix; }
	float GetCameraDirection() { return m_Yaw; }
};
