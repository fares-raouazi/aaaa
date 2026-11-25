#include "pch.h"
#include "Wall.h"

void Wall::SetLine(XMFLOAT3 pos, XMFLOAT3 normal)
{
    m_line.pos = pos;
    m_line.normal = normal;
}

void Wall::CreateWallEntity()
{
    m_wallMesh.CreateRectangle(50, 0.5f, 50, CPU_GRAY);


    m_wallMaterial.lighting = CPU_LIGHTING_GOURAUD;
    //m_sphereMaterial.color = { 0.f,1.f,5.f };

    m_pEntity = cpuEngine.CreateEntity();

    m_pEntity->SetRigidBody(true);
    m_pEntity->SetTag(SPHERE);

    m_pEntity->pMesh = &m_wallMesh;
    //m_sphereMaterial.pTexture = &m_sphereTexture;
    m_pEntity->pMaterial = &m_wallMaterial;

    //m_pEntity->transform.SetPosition( 0.f,0.f,0.f);
}
