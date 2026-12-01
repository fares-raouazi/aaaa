#pragma once
#include "Obstacle.h"

#define MAXHP 3

class DestructibleObs : public Obstacle
{
private :
    int m_hp = MAXHP;

public :

    void Create() override;

    void OnCollideEffect(Animal* collidedWith) override;
};

