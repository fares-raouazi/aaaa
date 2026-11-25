#include "pch.h"
#include "Wall.h"

void Wall::SetLine(XMFLOAT3 pos, XMFLOAT3 normal)
{
    m_pEntity->line.pos = pos;
    m_pEntity->line.normal = normal;
}

void Wall::CreateFloorEntity()
{
    m_wallMesh.CreateRectangle(20, 1.f, 20);


    m_wallMaterial.lighting = CPU_LIGHTING_UNLIT;
    //m_sphereMaterial.color = { 0.f,1.f,5.f };

    m_pEntity = cpuEngine.CreateEntity();

    m_pEntity->SetRigidBody(true);
    m_pEntity->SetTag(AABB);

    m_pEntity->pMesh = &m_wallMesh;
    //m_sphereMaterial.pTexture = &m_sphereTexture;
    m_pEntity->pMaterial = &m_wallMaterial;

    //m_pEntity->transform.SetPosition( 0.f,0.f,0.f);
}

void Wall::CreateWallEntity()
{
    m_wallMesh.CreateRectangle(1, 29, 20);


    m_wallMaterial.lighting = CPU_LIGHTING_UNLIT;
    //m_sphereMaterial.color = { 0.f,1.f,5.f };

    m_pEntity = cpuEngine.CreateEntity();

    m_pEntity->SetRigidBody(true);
    m_pEntity->SetTag(AABB);

    m_pEntity->pMesh = &m_wallMesh;
    //m_sphereMaterial.pTexture = &m_sphereTexture;
    m_pEntity->pMaterial = &m_wallMaterial;

    //m_pEntity->transform.SetPosition( 0.f,0.f,0.f);
}
