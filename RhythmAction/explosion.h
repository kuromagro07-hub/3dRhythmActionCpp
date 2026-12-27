// Explosionコンポーネント定義 [explosion.h]
#pragma once
#include "renderer.h"
#include "GameObject.h"

class Explosion : public GameObject
{
private:

	static ID3D11Buffer*				m_VertexBuffer;
	static ID3D11ShaderResourceView* m_Texture;

	int m_Count = 0;			//フレーム

public:
	static void Load();
	static void Unload();

	void Init() override;
	void Draw() override;
	void Update() override;
};
