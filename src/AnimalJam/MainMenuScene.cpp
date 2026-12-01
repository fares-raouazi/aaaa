#include "pch.h"
#include "SceneManager.h"
#include "MainMenuScene.h"
#include "GameScene.h"
#include "CreditScene.h"

void MainMenuScene::OnInitialize()
{
    ShowCursor(true);

    cpuEngine.m_skyColor = CPU_BLUE;
    cpuEngine.m_groundColor = CPU_BLACK;

    XMFLOAT2 centerWindow;
    centerWindow.x = float(cpuDevice.GetWidth()) * 0.5f;
    centerWindow.y = float(cpuDevice.GetHeight()) * 0.5f;



    //BackGround
    {
        m_pBackgroundSprite = cpuEngine.CreateSprite();

        m_pTextureBg.Load("../../res/mainMenu3.png");

        m_pBackgroundSprite->pTexture = &m_pTextureBg;
        m_pBackgroundSprite->x = centerWindow.x;
        m_pBackgroundSprite->y = centerWindow.y;

        m_pBackgroundSprite->CenterAnchor();
    }


    //Buttons
    {
        m_pTextureButtonPlay.Load("../../res/Buttons/PlaySur.png");
        m_pTextureButtonPlaySur.Load("../../res/Buttons/Play.png");

        m_pTextureButtonCredit.Load("../../res/Buttons/CreditsSur.png");
        m_pTextureButtonCreditSur.Load("../../res/Buttons/Credits.png");

        m_pTextureButtonQuit.Load("../../res/Buttons/QuitSur.png");
        m_pTextureButtonQuitSur.Load("../../res/Buttons/Quit.png");

        float quarterX = centerWindow.x * 0.5;
        float quarterY = centerWindow.y * 0.5;

        m_buttonPlay.Create(&m_pTextureButtonPlay, centerWindow.x, quarterY * 1.5f);
        m_buttonCredit.Create(&m_pTextureButtonCredit, centerWindow.x, quarterY * 2.f);
        m_buttonQuit.Create(&m_pTextureButtonQuit, centerWindow.x, quarterY * 2.5f);

        m_vpButton.push_back(&m_buttonPlay);
        m_vpButton.push_back(&m_buttonCredit);
        m_vpButton.push_back(&m_buttonQuit);

        m_buttonPlay.SetButton(+[]()
            {
                SceneManager* sceneManager = &SceneManager::GetInstance();

                GameScene* gameScene = sceneManager->GetScene<GameScene>();

                if (gameScene != nullptr)
                    sceneManager->ChangeCurrentScene(gameScene);
            });

        m_buttonCredit.SetButton(+[]()
            {
                SceneManager* sceneManager = &SceneManager::GetInstance();

                CreditScene* creditScene = sceneManager->GetScene<CreditScene>();

                if (creditScene != nullptr)
                    sceneManager->ChangeCurrentScene(creditScene);
            });


        m_buttonQuit.SetButton(+[]()
            {
                cpuEngine.Quit();
            });


        m_pBackgroundSprite->z = 0.0f;

        m_buttonPlay.GetSprite()->z = 1.0f;
        m_buttonCredit.GetSprite()->z = 1.0f;
        m_buttonQuit.GetSprite()->z = 1.0f;
    }

}

void MainMenuScene::OnUpdate()
{
    m_buttonPlay.GetSprite()->pTexture = &m_pTextureButtonPlay;
    m_buttonCredit.GetSprite()->pTexture = &m_pTextureButtonCredit;
    m_buttonQuit.GetSprite()->pTexture = &m_pTextureButtonQuit;

    for (int i = 0; i < m_vpButton.size(); i++)
    {
        m_vpButton[i]->Update();

        if (m_vpButton.empty())
            return;

        if (m_vpButton[i]->IsOverfly())
        {
            if (m_vpButton[i] == &m_buttonPlay)
                m_buttonPlay.GetSprite()->pTexture = &m_pTextureButtonPlaySur;

            if (m_vpButton[i] == &m_buttonCredit)
                m_buttonCredit.GetSprite()->pTexture = &m_pTextureButtonCreditSur;

            if (m_vpButton[i] == &m_buttonQuit)
                m_buttonQuit.GetSprite()->pTexture = &m_pTextureButtonQuitSur;
        }
    }
}

void MainMenuScene::OnRender()
{
}

void MainMenuScene::OnExit()
{
    if (m_pBackgroundSprite)
    {
        cpuEngine.Release(m_pBackgroundSprite);
        m_pBackgroundSprite = nullptr;
    }


    m_buttonPlay.Destroy();
    m_buttonCredit.Destroy();
    m_buttonQuit.Destroy();

    m_vpButton.clear();
}
