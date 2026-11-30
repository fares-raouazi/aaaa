#include "pch.h"
#include "SceneManager.h"
#include "CreditScene.h"
#include "MainMenuScene.h"

CreditScene::~CreditScene()
{
}

void CreditScene::OnInitialize()
{
    XMFLOAT2 centerWindow;
    centerWindow.x = float(cpuDevice.GetWidth()) * 0.5f;
    centerWindow.y = float(cpuDevice.GetHeight()) * 0.5f;

    XMFLOAT2 sizeWindow;
    sizeWindow.x = cpuWindow.GetWidth();
    sizeWindow.y = cpuWindow.GetHeight();



    m_pTextureButtonBack.Load("../../res/Buttons/BackSur.png");
    m_pTextureButtonBackSur.Load("../../res/Buttons/Back.png");

    m_buttonBack.Create(&m_pTextureButtonBack, centerWindow.x, centerWindow.y * 1.2f);

    m_buttonBack.SetButton(+[]()
        {
            SceneManager* sceneManager = &SceneManager::GetInstance();

            MainMenuScene* menuScene = sceneManager->GetScene<MainMenuScene>();

            if (menuScene != nullptr)
                sceneManager->ChangeCurrentScene(menuScene);
        });


    m_pBackgroundSprite = cpuEngine.CreateSprite();

    if (m_pBackgroundSprite)
    {
        bool failedBg = m_pTextureBg.Load("../../res/creditsBack.png");

        float width = m_pTextureBg.width;
        float height = m_pTextureBg.height;

        m_pBackgroundSprite->pTexture = &m_pTextureBg;
        m_pBackgroundSprite->x = centerWindow.x;
        m_pBackgroundSprite->y = centerWindow.y;

        m_pBackgroundSprite->CenterAnchor();
    }
}

void CreditScene::OnUpdate()
{
    XMFLOAT2 cursorPos;
    cpuEngine.GetCursor(cursorPos);


    m_buttonBack.GetSprite()->pTexture = &m_pTextureButtonBack;

    m_buttonBack.Update();

    if (m_buttonBack.IsOverfly())
        m_buttonBack.GetSprite()->pTexture = &m_pTextureButtonBackSur;
}

void CreditScene::OnRender()
{
}

void CreditScene::OnExit()
{
    if (m_pBackgroundSprite)
    {
        cpuEngine.Release(m_pBackgroundSprite);
        m_pBackgroundSprite = nullptr;
    }

    m_buttonBack.Destroy();
}
