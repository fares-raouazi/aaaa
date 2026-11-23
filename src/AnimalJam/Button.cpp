#include "pch.h"
#include "Button.h"

Button::~Button()
{
    Destroy();
}

void Button::Create(cpu_texture* p_texture, int p_x, int p_y)
{
    Destroy();

    m_pSprite = cpuEngine.CreateSprite();

    m_pSprite->pTexture = p_texture;
    m_pSprite->x = p_x;
    m_pSprite->y = p_y;

    m_pSprite->CenterAnchor();
}

void Button::Update()
{
    m_overFly = false;

    if (m_pSprite == nullptr || m_pSprite->visible == false)
        return;

    XMFLOAT2 mousePos;
    cpuEngine.GetCursor(mousePos);

    int left = m_pSprite->x - m_pSprite->anchorX;
    int top = m_pSprite->y - m_pSprite->anchorY;
    int right = m_pSprite->x + m_pSprite->anchorX;
    int bottom = m_pSprite->y + m_pSprite->anchorY;

    m_overFly = (
        mousePos.x >= left &&
        mousePos.y >= top &&
        mousePos.x < right &&
        mousePos.y < bottom
        );

    if (m_overFly == false)
        return;

    if (cpuInput.vi.IsKeyReleased(VK_LBUTTON) && m_button)
        m_button();
}

void Button::Destroy()
{
    if (m_pSprite)
    {
        SetVisible(false);
        cpuEngine.Release(m_pSprite);
        m_pSprite = nullptr;
    }

    m_button = nullptr;
    m_overFly = false;
}

void Button::SetVisible(bool p_visible)
{
    if (m_pSprite)
        m_pSprite->visible = p_visible;
}

void Button::SetPosition(int p_x, int p_y)
{
    m_pSprite->x = p_x;
    m_pSprite->y = p_y;
}

