#pragma once
#include "Scene.h"
#include "Button.h"

class MainMenuScene : public Scene
{
private:
	std::vector<Button*> m_vpButton;

	Button m_buttonPlay;
	Button m_buttonPlayTest;
	Button m_buttonCredit;
	Button m_buttonQuit;

	cpu_texture m_pTextureButtonPlay;
	cpu_texture m_pTextureButtonPlaySur;

	cpu_texture m_pTextureButtonPlayTest;
	cpu_texture m_pTextureButtonPlayTestSur;

	cpu_texture m_pTextureButtonCredit;
	cpu_texture m_pTextureButtonCreditSur;

	cpu_texture m_pTextureButtonQuit;
	cpu_texture m_pTextureButtonQuitSur;

	cpu_sprite* m_pBackgroundSprite = nullptr;
	cpu_texture m_pTextureBg;

public:
	void OnInitialize()override;
	void OnUpdate()override;
    void OnRender() override;
    void OnExit()override;
};

