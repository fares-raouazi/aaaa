#include "pch.h"
#include "Sphere.h"



Sphere::~Sphere()
{
    if (m_pEntity)
    {
        cpuEngine.Release(m_pEntity);
        m_pEntity = nullptr;
    }
}

void Sphere::CreateSphereEntity()
{
    m_sphereMesh.CreateSphere(2,14,14, CPU_BLACK);


    //m_sphereMaterial.lighting = CPU_LIGHTING_UNLIT;
    //m_sphereMaterial.color = { 0.f,1.f,5.f };

    m_pEntity = cpuEngine.CreateEntity();

    m_pEntity->SetRigidBody(true);
    m_pEntity->SetTag(SPHERE);

    m_pEntity->pMesh = &m_sphereMesh;
    //m_sphereMaterial.pTexture = &m_sphereTexture;
    m_pEntity->pMaterial = &m_sphereMaterial;

    //m_pEntity->transform.SetPosition( 0.f,0.f,0.f);

}
