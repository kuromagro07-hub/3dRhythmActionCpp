// Playerオブジェクト定義 [player.h]
#pragma once

#include "gameObject.h"

class Player : public GameObject
{

private:
	DirectX::XMFLOAT3	m_Velocity{};
	class Audio* m_SE{};
	class AnimationModel* m_Model{};
	int m_Frame{};
	float m_BrendRate = 1.0f;
public:
	void Init() override;
	void Update() override;

};
