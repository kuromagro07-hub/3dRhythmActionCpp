// Tankオブジェクト [tank.h]
#pragma once
#include "gameObject.h"

class Tank : public GameObject
{
private:
	GameObject*	m_Child{};		// 砲塔(子)
	GameObject*	m_GrandChild{};	// 砲身(孫)
	float		m_MoveTime{};
	float		m_BulletTime{};

public:
	void Init() override;
	void Update() override;
};
