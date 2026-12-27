// 立方体クラス実装 (cube.cpp)
#include "renderer.h"
#include "cube.h"
#include "CreateTexture.h"

namespace {
	DirectX::XMFLOAT3 g_Position[8] = {
		{-0.5f, -0.5f, -0.5f},	// 左下前
		{ 0.5f, -0.5f, -0.5f},	// 右下前
		{-0.5f,  0.5f, -0.5f},	// 左上前
		{ 0.5f,  0.5f, -0.5f},	// 右上前
		{-0.5f, -0.5f,  0.5f},	// 左下後
		{ 0.5f, -0.5f,  0.5f},	// 右下後
		{-0.5f,  0.5f,  0.5f},	// 左上後
		{ 0.5f,  0.5f,  0.5f},	// 右上後
	};
	DirectX::XMFLOAT3 g_Normal[6] = {
		{-1.0f,  0.0f,  0.0f},	// 左
		{ 1.0f,  0.0f,  0.0f},	// 右
		{ 0.0f, -1.0f,  0.0f},	// 下
		{ 0.0f,  1.0f,  0.0f},	// 上
		{ 0.0f,  0.0f, -1.0f},	// 前
		{ 0.0f,  0.0f,  1.0f},	// 後
	};
	DirectX::XMFLOAT4 g_Diffuse = {1.0f, 1.0f, 1.0f, 1.0f};
	DirectX::XMFLOAT2 g_TexCoord[4] = {
		{0.0f, 0.0f},	// 左上
		{1.0f, 0.0f},	// 右上
		{0.0f, 1.0f},	// 左下
		{1.0f, 1.0f},	// 右下
	};
	UINT g_Taple[24] = {
		6, 2, 4, 0,		// 左上後, 左上前, 左下後, 左下前
		3, 7, 1, 5,		// 右上前, 右上後, 右下前, 右下後
		0, 1, 4, 5,		// 左下前, 右下前, 左下後, 右下後
		6, 7, 2, 3,		// 左上後, 右上後, 左上前, 右上前
		2, 3, 0, 1,		// 左上前, 右上前, 左下前, 右下前
		7, 6, 5, 4,		// 右上後, 左上後, 右下後, 左下後
	};
}

void Cube::Init(const char* TextureName)
{
	VERTEX_3D vertex[24];
	for (int i = 0; i < 24; ++i) {
		vertex[i].Position = g_Position[g_Taple[i]];
		vertex[i].Normal = g_Normal[i / 4];
		vertex[i].Diffuse = g_Diffuse;
		vertex[i].TexCoord = g_TexCoord[i % 4];
	}

	UINT index[36] = {
		 0,  1,  2,  2,  1,  3,
		 4,  5,  6,  6,  5,  7,
		 8,  9, 10, 10,  9, 11,
		12, 13, 14, 14, 13, 15,
		16, 17, 18, 18, 17, 19,
		20, 21, 22, 22, 21, 23,
	};

	// 頂点バッファ生成
	{
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.ByteWidth = sizeof(VERTEX_3D) * 24;
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;

		D3D11_SUBRESOURCE_DATA sd;
		ZeroMemory(&sd, sizeof(sd));
		sd.pSysMem = vertex;

		Renderer::GetDevice()->CreateBuffer(&bd, &sd, &m_VertexBuffer);
	}

	// インデックスバッファ生成
	{
		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.ByteWidth = sizeof(UINT) * 36;
		bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
		bd.CPUAccessFlags = 0;

		D3D11_SUBRESOURCE_DATA sd;
		ZeroMemory(&sd, sizeof(sd));
		sd.pSysMem = index;

		Renderer::GetDevice()->CreateBuffer(&bd, &sd, &m_IndexBuffer);
	}

	// テクスチャ読み込み
	CreateTextureFromFile(Renderer::GetDevice(), TextureName, &m_Texture);
	assert(m_Texture);

}

void Cube::Uninit()
{
	m_VertexBuffer->Release();
	m_IndexBuffer->Release();
	m_Texture->Release();
}

void Cube::Draw()
{

	// 頂点/インデックス バッファ設定
	UINT stride = sizeof( VERTEX_3D );
	UINT offset = 0;
	Renderer::GetDeviceContext()->IASetVertexBuffers( 0, 1, &m_VertexBuffer, &stride, &offset );
	Renderer::GetDeviceContext()->IASetIndexBuffer( m_IndexBuffer, DXGI_FORMAT_R32_UINT, 0 );

	// マテリアル設定
	MATERIAL material;
	ZeroMemory( &material, sizeof( material ) );
	material.Diffuse = DirectX::XMFLOAT4( 1.0f, 1.0f, 1.0f, 1.0f );
	material.TextureEnable = TRUE;
	Renderer::SetMaterial( material );

	// テクスチャ設定
	Renderer::GetDeviceContext()->PSSetShaderResources( 0, 1, &m_Texture );

	// プリミティブトポロジ設定
	Renderer::GetDeviceContext()->IASetPrimitiveTopology( D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST );

	// ポリゴン描画
	Renderer::GetDeviceContext()->DrawIndexed( 36, 0, 0 );
}
