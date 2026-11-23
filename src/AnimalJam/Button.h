#pragma once
#include <functional>
#include "cpu-engine.h"

class Button
{
private:
	cpu_sprite* m_pSprite = nullptr;
	bool m_overFly = false;

	std::function<void()> m_button;

public:
    ~Button();

    void Create(cpu_texture* p_texture, int p_x, int p_y);
    void Update();
    void Destroy();

    void SetVisible(bool p_visible);
    void SetPosition(int p_x, int p_y);

    bool IsOverfly() const { return m_overFly; }
    cpu_sprite* GetSprite() const { return m_pSprite; }

    void SetButton(std::function<void()> p_function) { m_button = p_function; }
};

