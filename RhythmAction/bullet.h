// 弾クラス定義 (bullet.h)
#pragma once

#include "gameObject.h"

class Bullet : public GameObject
{

private:
	DirectX::XMFLOAT3 m_Verocity;	//速度

public:
	static void Load();
	static void Unload();

	void Init() override;
	void Update() override;

	void SetVelocity(DirectX::XMFLOAT3 Velocity) { m_Verocity = Velocity; }

};
