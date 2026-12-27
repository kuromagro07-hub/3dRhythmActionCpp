// エネミークラス定義 (enemy.h)
#pragma once

#include "gameObject.h"

class Enemy : public GameObject
{

private:

public:
	void Init() override;
	void Update() override;

};
