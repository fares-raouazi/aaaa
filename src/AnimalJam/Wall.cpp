#include "pch.h"
#include "Wall.h"

Wall::~Wall()
{
}

void Wall::SetLine(XMFLOAT3 pos, XMFLOAT3 normal)
{
    m_pEntity->line.pos = pos;
    m_pEntity->line.normal = normal;
}

void Wall::CreateWallEntity()
{
    m_wallMesh.CreateRectangle(width, height, depth, CPU_GREEN);


    m_wallMaterial.lighting = CPU_LIGHTING_GOURAUD;
    //m_sphereMaterial.color = { 0.f,1.f,5.f };

    m_pEntity = cpuEngine.CreateEntity();

    m_pEntity->SetRigidBody(true);
    m_pEntity->SetTag(LINE);

    m_pEntity->pMesh = &m_wallMesh;
    //m_sphereMaterial.pTexture = &m_sphereTexture;
    m_pEntity->pMaterial = &m_wallMaterial;

    //m_pEntity->transform.SetPosition( 0.f,0.f,0.f);
}

void Wall::Destroy()
{
    m_pEntity = cpuEngine.Release(m_pEntity);
}
