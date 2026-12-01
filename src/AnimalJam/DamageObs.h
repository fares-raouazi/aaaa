#pragma once
#include "Obstacle.h"
class DamageObs : public Obstacle
{
    void Create() override;

    void OnCollideEffect(Animal* collidedWith) override;
};
