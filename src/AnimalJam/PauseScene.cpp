#include "pch.h"
#include "SceneManager.h"
#include "PauseScene.h"
#include "GameScene.h"
#include "MainMenuScene.h"

void PauseScene::OnInitialize()
{
    XMFLOAT2 centerWindow;
    centerWindow.x = float(cpuDevice.GetWidth()) * 0.5f;
    centerWindow.y = float(cpuDevice.GetHeight()) * 0.5f;

    XMFLOAT2 sizeWindow;
    sizeWindow.x = cpuWindow.GetWidth();
    sizeWindow.y = cpuWindow.GetHeight();


    m_pBackgroundSprite = cpuEngine.CreateSprite();

    if (m_pBackgroundSprite)
    {
        bool failedBg = m_pTextureBg.Load("../../res/menuPause.png");

        m_pBackgroundSprite->pTexture = &m_pTextureBg;
        m_pBackgroundSprite->x = centerWindow.x;
        m_pBackgroundSprite->y = centerWindow.y;
        m_pBackgroundSprite->z = -2.f;

        m_pBackgroundSprite->CenterAnchor();
    }

    m_pTextureButtonPlay.Load("../../res/Buttons/PlaySur.png");
    m_pTextureButtonPlaySur.Load("../../res/Buttons/Play.png");

    m_pTextureButtonMainMenu.Load("../../res/Buttons/MenuSur.png");
    m_pTextureButtonMainMenuSur.Load("../../res/Buttons/Menu.png");

    m_pTextureButtonQuit.Load("../../res/Buttons/QuitSur.png");
    m_pTextureButtonQuitSur.Load("../../res/Buttons/Quit.png");

    m_pTextureButtonRestart.Load("../../res/Buttons/RestartSur.png");
    m_pTextureButtonRestartSur.Load("../../res/Buttons/Restart.png");

    float quarterY = centerWindow.y * 0.5;

    m_buttonPlay.Create(&m_pTextureButtonPlay, centerWindow.x, quarterY * 1.5f);
    m_buttonMainMenu.Create(&m_pTextureButtonMainMenu, centerWindow.x, quarterY * 2.f);
    m_buttonRestart.Create(&m_pTextureButtonRestart, centerWindow.x, quarterY * 2.5f);
    m_buttonQuit.Create(&m_pTextureButtonQuit, centerWindow.x, quarterY * 3.f);

    m_buttonPlay.GetSprite()->z = 1.f;
    m_buttonMainMenu.GetSprite()->z = 1.f;
    m_buttonRestart.GetSprite()->z = 1.f;
    m_buttonQuit.GetSprite()->z = 1.f;

    m_vpButton.push_back(&m_buttonPlay);
    m_vpButton.push_back(&m_buttonMainMenu);
    m_vpButton.push_back(&m_buttonRestart);
    m_vpButton.push_back(&m_buttonQuit);

    m_buttonPlay.SetButton(+[]()
        {
            SceneManager* sceneManager = &SceneManager::GetInstance();

            GameScene* gameScene = sceneManager->GetScene<GameScene>();

            if (gameScene != nullptr)
                sceneManager->ChangeCurrentScene(gameScene);
        });

    m_buttonMainMenu.SetButton(+[]()
        {
            SceneManager* sceneManager = &SceneManager::GetInstance();

            MainMenuScene* mainMenu = sceneManager->GetScene<MainMenuScene>();

            if (mainMenu != nullptr)
                sceneManager->ChangeCurrentScene(mainMenu);
        });

    m_buttonRestart.SetButton(+[]()
        {
            SceneManager* sceneManager = &SceneManager::GetInstance();

            GameScene* gameScene = sceneManager->GetScene<GameScene>();

            if (gameScene != nullptr)
            {
                gameScene->SetRestart(true);
                sceneManager->ChangeCurrentScene(gameScene);
            }
        });


    m_buttonQuit.SetButton(+[]()
        {
            cpuEngine.Quit();
        });
}

void PauseScene::OnUpdate()
{

    m_buttonPlay.GetSprite()->pTexture = &m_pTextureButtonPlay;
    m_buttonMainMenu.GetSprite()->pTexture = &m_pTextureButtonMainMenu;
    m_buttonRestart.GetSprite()->pTexture = &m_pTextureButtonRestart;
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

            if (m_vpButton[i] == &m_buttonMainMenu)
                m_buttonMainMenu.GetSprite()->pTexture = &m_pTextureButtonMainMenuSur;

            if (m_vpButton[i] == &m_buttonRestart)
                m_buttonRestart.GetSprite()->pTexture = &m_pTextureButtonRestartSur;

            if (m_vpButton[i] == &m_buttonQuit)
                m_buttonQuit.GetSprite()->pTexture = &m_pTextureButtonQuitSur;
        }
    }
}

void PauseScene::OnRender()
{
}

void PauseScene::OnExit()
{
    if (m_pBackgroundSprite)
    {
        cpuEngine.Release(m_pBackgroundSprite);
        m_pBackgroundSprite = nullptr;
    }

    cpuEngine.GetCamera()->transform.SetPosition(0.f, 12.f, -30.f);

    m_buttonPlay.Destroy();
    m_buttonQuit.Destroy();
    m_buttonRestart.Destroy();
    m_buttonMainMenu.Destroy();

    m_vpButton.clear();
}
