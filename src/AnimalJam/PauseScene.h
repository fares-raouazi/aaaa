#pragma once
#include "Scene.h"
#include "Button.h"

class PauseScene : public Scene
{
private:
	std::vector<Button*> m_vpButton;

	Button m_buttonPlay;
	Button m_buttonMainMenu;
	Button m_buttonRestart;
	Button m_buttonQuit;

	cpu_texture m_pTextureButtonPlay;
	cpu_texture m_pTextureButtonPlaySur;

	cpu_texture m_pTextureButtonMainMenu;
	cpu_texture m_pTextureButtonMainMenuSur;

	cpu_texture m_pTextureButtonQuit;
	cpu_texture m_pTextureButtonQuitSur;

	cpu_texture m_pTextureButtonRestart;
	cpu_texture m_pTextureButtonRestartSur;

	cpu_sprite* m_pBackgroundSprite = nullptr;
	cpu_texture m_pTextureBg;

public:
	void OnInitialize()override;
	void OnUpdate()override;
    void OnRender() override;
    void OnExit()override;
};

