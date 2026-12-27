// ResultÉVÅ[Éì [result.cpp]
#include "manager.h"
#include "renderer.h"
#include "input.h"
#include "result.h"
#include "title.h"
#include "shader.h"
#include "sprite.h"
#include "transition.h"

void Result::Init()
{
	GameObject* resultLogo = AddGameObject<GameObject>(3);
	resultLogo->AddComponent<Shader>()->Load("shader/unlitTextureVS.cso", "shader/unlitTexturePS.cso");
	resultLogo->AddComponent<Sprite>()->Init(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, "asset/texture/result.jpg");

	m_Transition = AddGameObject<Transition>(4);
	m_Transition->FadeIn();
}

void Result::Update()
{
	if (m_Transition->GetState() == Transition::State::Stop)
	{
		if (Input::GetKeyTrigger(VK_RETURN))
		{
			m_Transition->FadeOut();
		}
	}
	if (m_Transition->GetState() == Transition::State::Finish)
	{
		Manager::SetScene<Title>();
	}
}
