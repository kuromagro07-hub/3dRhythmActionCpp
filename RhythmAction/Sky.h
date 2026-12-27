//sky.h スカイドーム

#pragma once
#include "GameObject.h"
class Sky : public GameObject
{
private:

public:
	void Init() override;
	void Update() override;
	void Uninit() override;
};

