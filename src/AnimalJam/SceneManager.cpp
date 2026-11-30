#include "pch.h"
#include "SceneManager.h"
#include "CreditScene.h"
#include "MainMenuScene.h"
#include "GameScene.h"
#include "PauseScene.h"
#include "TestScene.h"



SceneManager::SceneManager()
{
	s_pSceneManager = this;
}

SceneManager::~SceneManager()
{
	for (Scene* scene : m_vpScenes)
		delete scene;

	m_vpScenes.clear();
	m_pCurrentScene = nullptr;
	s_pSceneManager = nullptr;
}

SceneManager& SceneManager::GetInstance()
{
	if (s_pSceneManager == nullptr)
		new SceneManager();

	return *s_pSceneManager;
}

void SceneManager::Destroy()
{
	delete s_pSceneManager;
	s_pSceneManager = nullptr;
}

void SceneManager::OnInitialize()
{
	MainMenuScene* mainMenu = new MainMenuScene();
	GameScene* gameScene = new GameScene();
	PauseScene* pauseScene = new PauseScene();
	CreditScene* creditScene = new CreditScene();
	TestScene* testScene = new TestScene();

	m_vpScenes.push_back(mainMenu);
	m_vpScenes.push_back(gameScene);
	m_vpScenes.push_back(pauseScene);
	m_vpScenes.push_back(creditScene);
	m_vpScenes.push_back(testScene);

	ChangeCurrentScene(gameScene);
}

void SceneManager::OnUpdate()
{
	if(m_pCurrentScene)
		m_pCurrentScene->OnUpdate();
}

void SceneManager::OnRender()
{
    if (m_pCurrentScene)
        m_pCurrentScene->OnRender();
}

void SceneManager::ChangeCurrentScene(Scene* currentScene)
{
	if (m_pCurrentScene == s_pSceneManager->GetScene<PauseScene>() && currentScene == s_pSceneManager->GetScene<GameScene>() && s_pSceneManager->GetScene<GameScene>()->GetRestart() == false)
	{
		m_pCurrentScene->OnExit();
		m_pCurrentScene = currentScene;
		return;
	}

	if (m_pCurrentScene == s_pSceneManager->GetScene<PauseScene>() && currentScene == s_pSceneManager->GetScene<GameScene>() && s_pSceneManager->GetScene<GameScene>()->GetRestart() == true)
	{
		currentScene->OnExit();
		m_pCurrentScene->OnExit();
		m_pCurrentScene = currentScene;
		m_pCurrentScene->OnInitialize();
		return;
	}

	if (m_pCurrentScene == s_pSceneManager->GetScene<GameScene>() && currentScene == s_pSceneManager->GetScene<PauseScene>())
	{
		m_pCurrentScene = currentScene;
		m_pCurrentScene->OnInitialize();
		return;
	}

	if (m_pCurrentScene)
		m_pCurrentScene->OnExit();

	m_pCurrentScene = currentScene;

	m_pCurrentScene->OnInitialize();
}

void SceneManager::Shutdown()
{
	for (Scene* scene : m_vpScenes)
	{
		scene->OnExit();
		delete scene;
	}

	m_vpScenes.clear();
	std::vector<Scene*>().swap(m_vpScenes); //échange le contenu avec un vecteur vide temporaire, ce qui permet de libérer l'ancien tableau de stockage
}
