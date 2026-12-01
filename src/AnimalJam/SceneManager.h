#pragma once
#include "Scene.h"

class SceneManager
{
private:
	inline static SceneManager* s_pSceneManager = nullptr;

	Scene* m_pCurrentScene = nullptr;
	std::vector<Scene*> m_vpScenes;

public:
	SceneManager();
	~SceneManager();

	static SceneManager& GetInstance();
	static void Destroy();

	void OnInitialize();
	void OnUpdate();
    void OnRender();

	void ChangeCurrentScene(Scene* currentScene);
	void Shutdown();

	Scene* GetCurrentScene() { return m_pCurrentScene; }

	template<typename T>
	T* GetScene()
	{
		for (Scene* scene : m_vpScenes)
		{
			T* result = dynamic_cast<T*>(scene);

			if (result != nullptr)
				return result;
		}

		return nullptr;
	}

};

