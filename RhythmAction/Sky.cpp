//Sky.cpp
//スカイドーム

#include "Sky.h"
#include "shader.h"
#include "modelRenderer.h"
#include "manager.h"
#include "camera.h"

void Sky::Init()
{
	AddComponent<Shader>()->Load("shader/unlitTextureVS.cso", "shader/unlitTexturePS.cso");	//シェーダー読み込み
	AddComponent<ModelRenderer>()->Load("asset/model/sky.obj");	//モデル読み込み
	SetScale(DirectX::XMFLOAT3(100,100,100));				//大きさ設定
}

void Sky::Update()
{
	Scene* scene = Manager::GetScene();		//シーン取得
	Camera* camera = scene->GetGameObject<Camera>();
	SetPosition(camera->GetPosition());
}

void Sky::Uninit()
{
}
