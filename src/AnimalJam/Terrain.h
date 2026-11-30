#pragma once

class Wall;

class Terrain
{
public :
    // entity
    std::vector<Wall*> m_pWalls;

public :
    void Create();
    void Update();
    void Destroy();
};

