#pragma once
#include "Scene.h"
#include "Button.h"

class CreditScene : public Scene
{
private:
	Button m_buttonBack;

	cpu_texture m_pTextureButtonBack;
	cpu_texture m_pTextureButtonBackSur;

	cpu_sprite* m_pBackgroundSprite = nullptr;
	cpu_texture m_pTextureBg;

public:
	~CreditScene();

	void OnInitialize()override;
	void OnUpdate()override;
    void OnRender() override;
    void OnExit()override;
};

