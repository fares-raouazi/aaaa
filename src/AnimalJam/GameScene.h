#pragma once
#include "Scene.h"

class Animal;
class Terrain;
class Obstacle;

class GameScene : public Scene
{
private:

    //resources
    cpu_mesh m_meshAnimal;
    cpu_mesh m_meshObstacle;
    cpu_mesh m_meshWall;
    cpu_mesh m_meshGround;

    cpu_material m_materialAnimalRed;
    cpu_material m_materialAnimalBlue;
    cpu_material m_materialObstacle;
    cpu_material m_materialWall;
    cpu_material m_materialGround;

    std::vector<Animal*> m_animals;
    std::vector<Obstacle*> m_obstacles;

    Terrain* m_terrain;

    bool m_restart = false;
    
public:

    GameScene();
    ~GameScene();

    void OnInitialize()override;
    void OnUpdate()override;
    void OnExit()override;

    void SetRestart(bool value) { m_restart = value; }
    bool GetRestart() const { return m_restart; }
};
