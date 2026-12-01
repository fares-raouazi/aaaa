#pragma once

class Scene
{
public:
	virtual ~Scene() = default;

	virtual void OnInitialize() = 0;
	virtual void OnUpdate() = 0;
    virtual void OnRender() = 0;
	virtual void OnExit() = 0;
};

