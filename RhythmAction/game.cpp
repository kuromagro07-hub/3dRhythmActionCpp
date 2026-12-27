// Gameシーン実装 [game.cpp]
#include "manager.h"
#include "renderer.h"

#include "transition.h"

#include "audio.h"

#include "camera.h"
#include "sky.h"
#include "field.h"
#include "player.h"
#include "enemy.h"
#include "bullet.h"
#include "explosion.h"
#include "box.h"
#include "cylinder.h"
#include "goal.h"

#include "game.h"
#include "result.h"
#include "input.h"
#include "score.h"
#include "tank.h"

#include "meshField.h"


void Game::Init()
{
	Bullet::Load();
	Explosion::Load();

	AddGameObject<Camera>();
	AddGameObject<Sky>();
	AddGameObject<MeshField>();
	{
		Box* box = AddGameObject<Box>();
		box->SetPosition(DirectX::XMFLOAT3(-5.0f, 0.0f, 5.0f));
		box->SetScale(DirectX::XMFLOAT3(3.0f, 1.0f, 3.0f));
	}
	{
		Box* box = AddGameObject<Box>();
		box->SetPosition(DirectX::XMFLOAT3(-11.0f, 0.0f, 5.0f));
		box->SetScale(DirectX::XMFLOAT3(3.0f, 2.0f, 3.0f));
	}
	{
		Box* box = AddGameObject<Box>();
		box->SetPosition(DirectX::XMFLOAT3(-11.0f, 0.0f, 11.0f));
		box->SetScale(DirectX::XMFLOAT3(3.0f, 3.0f, 3.0f));
	}
	{
		Cylinder* cylinder = AddGameObject<Cylinder>();
		cylinder->SetPosition(DirectX::XMFLOAT3(-11.0f, 0.0f, 20.0f));
		cylinder->SetScale(DirectX::XMFLOAT3(3.0f, 6.0f, 3.0f));
	}
	{
		Box* box = AddGameObject<Box>();
		box->SetPosition(DirectX::XMFLOAT3(0.0f, 0.0f, 20.0f));
		box->SetScale(DirectX::XMFLOAT3(9.0f, 3.0f, 1.0f));
	}
	{
		Cylinder* cylinder = AddGameObject<Cylinder>();
		cylinder->SetPosition(DirectX::XMFLOAT3(11.0f, 0.0f, 20.0f));
		cylinder->SetScale(DirectX::XMFLOAT3(3.0f, 6.0f, 3.0f));
	}
	{
		Goal* goal = AddGameObject<Goal>();
		goal->SetPosition(DirectX::XMFLOAT3(11.0f, 9.0f, 20.0f));
		goal->SetScale(DirectX::XMFLOAT3(0.5f, 0.5f, 0.5f));
	}

	AddGameObject<Player>();

	AddGameObject<Enemy>()->SetPosition(DirectX::XMFLOAT3(0.0f, 0.0f, 5.0f));
	AddGameObject<Enemy>()->SetPosition(DirectX::XMFLOAT3(5.0f, 0.0f, 5.0f));
	AddGameObject<Enemy>()->SetPosition(DirectX::XMFLOAT3(10.0f, 0.0f, 5.0f));
	AddGameObject<Enemy>()->SetPosition(DirectX::XMFLOAT3(15.0f, 0.0f, 5.0f));

	AddGameObject<Tank>()->SetPosition(DirectX::XMFLOAT3(15.0f, 0.0f, -10.0f));

	AddGameObject<Score>(3);

	m_BGM = AddGameObject<GameObject>(1)->AddComponent<Audio>();
	m_BGM->Load("asset/audio/bgm.wav");
	m_BGM->Play(true);		//trueでループ再生

	m_Transition = AddGameObject<Transition>(4);		//4は状態を表す
	m_Transition->FadeIn();
}

void Game::Uninit()
{
	Explosion::Unload();
	Bullet::Unload();
}

void Game::Update()
{
	//強制的に画面転換開始
	if (m_Transition->GetState() == Transition::State::Stop && 
		(Input::GetKeyTrigger(VK_RETURN)))
	{
		m_Transition->FadeOut();
	}

	if (!m_Goal)
	{
		Goal* goal = GetGameObject<Goal>();
		if (!goal)
		{
			m_Goal = true;
			//Manager::SetScene<Result>();
			Invoke([=]() {m_Transition->FadeOut(); }, 2000);
		}
	}
	if (m_Transition->GetState() == Transition::State::Finish)
	{
		Manager::SetScene<Result>();
	}
}
