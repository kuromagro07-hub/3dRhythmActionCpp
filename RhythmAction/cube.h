// —§•û‘ÌƒNƒ‰ƒX’è‹` (cube.h)
#pragma once
#include "renderer.h"
#include "component.h"

class Cube : public Component
{
private:

	ID3D11Buffer*				m_VertexBuffer{};
	ID3D11Buffer*				m_IndexBuffer{};
	ID3D11ShaderResourceView*	m_Texture{};

	ID3D11VertexShader*			m_VertexShader{};
	ID3D11PixelShader*			m_PixelShader{};
	ID3D11InputLayout*			m_VertexLayout{};

public:
	using Component::Component;

	void Init(const char* TextureName);
	void Uninit() override;
	void Draw() override;
};
