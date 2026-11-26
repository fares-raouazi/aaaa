#include "pch.h"
cpu_entity::cpu_entity()
{
    pMesh = nullptr;
    pMaterial = nullptr;
    lifetime = 0.0f;
    tile = 0;
    depth = CPU_DEPTH_READ | CPU_DEPTH_WRITE;
    visible = true;
    clipped = false;
    collisionType = NONE;
    rigidBody = false;
}

void cpu_entity::UpdateCollider()
{
    sphere.center = transform.pos;
}

void cpu_entity::CalculSpeed()
{
    float dt = cpuTime.delta;

    if (dt <= 0.f)
    {
        speed = 0.f;
        return;
    }

    XMFLOAT3 currentPos = transform.pos;

    XMFLOAT3 displacement = { currentPos.x - previousPos.x, currentPos.y - previousPos.y, currentPos.z - previousPos.z };

    float distance = sqrtf(displacement.x * displacement.x + displacement.z * displacement.z);

    speed = distance / dt;
}

void cpu_entity::FixedUpdate()
{
    
    
    float fixedDt = cpuEngine.GetFixedDeltaTime();

    transform.pos.x += velocity.x * fixedDt;
    transform.pos.y += velocity.y * fixedDt;
    transform.pos.z += velocity.z * fixedDt;

}

bool cpu_entity::IsColliding(cpu_entity* other)
{
    if (collisionType == SPHERE)
    {
        if (other->collisionType == SPHERE)
        {
            return IsCollidingSphere(other);
        }
        else if (other->collisionType == AABB)
        {
            return IsCollidingBoth(other->aabb, this);
        }
    }

    else if (collisionType == AABB)
    {
        if (other->collisionType == SPHERE)
        {
            return IsCollidingBoth(aabb, other);
        }
    }

    return false;
}

bool cpu_entity::IsCollidingSphere(cpu_entity* other)
{
    return cpu::SphereSphere(sphere.center, radius, other->sphere.center, other->radius);
}

bool cpu_entity::IsCollidingRay(cpu_ray ray)
{
    XMFLOAT3 hit;
    return cpu::RaySphere(ray, sphere.center, radius, hit);
}

bool cpu_entity::IsCollidingBoth(cpu_aabb aabb, cpu_entity* sphere)
{
    return cpu::SphereAABB(sphere->sphere.center, sphere->radius, aabb);
}

void cpu_entity::ReactCollision(cpu_entity* other)
{
    if (collisionType == SPHERE)
    {
        if (other->collisionType == SPHERE)
        {
            ReactCollisionSphere(other);
        }
        else if (other->collisionType == AABB)
        {
            ReactCollisionBoth(other);
        }
    }

    else if (collisionType == AABB)
    {
        if (other->collisionType == SPHERE)
        {
            other->ReactCollisionBoth(this);
        }
    }
}

void cpu_entity::ReactCollisionSphere(cpu_entity* other)
{
    Vector3f delta = other->sphere.center - sphere.center;
    float dist = sqrt(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    float minDist = radius + other->radius;

    if (dist >= minDist || dist == 0.0f)
        return;

    Vector3f normal = delta.Normalized();
    float overlap = minDist - dist;

    Vector3f correction = normal * (overlap * 0.5f);
    Vector3f newCenterA = sphere.center - correction;
    Vector3f newCenterB = other->sphere.center + correction;
    sphere.center = { newCenterA.x, newCenterA.y, newCenterA.z };
    other->sphere.center = { newCenterB.x, newCenterB.y, newCenterB.z };

    transform.pos = sphere.center;
    other->transform.pos = other->sphere.center;

    Vector3f relativeVelocity = other->velocity - velocity;
    float velAlongNormal = relativeVelocity.Dot(relativeVelocity, normal);

    if (velAlongNormal > 0.0f)
        return;

    float restitution = 0.8f;

    float invMassSum = 2.0f;

    float j = -(1.0f + restitution) * velAlongNormal;
    j /= invMassSum;

    Vector3f impulsion = normal * j;

    velocity -= impulsion;
    other->velocity += impulsion;
}

void cpu_entity::ReactCollisionBoth(cpu_entity* other)
{
    float dot = velocity.Dot(velocity, other->line.normal);

    Vector3f delta =  sphere.center - other->line.pos;
    float dist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    float minDist = radius* radius;

    if (dist >= minDist || dist == 0.0f)
        return;

    Vector3f normal = delta.Normalized();

    float overlap = minDist - dist;


    Vector3f newPosA = sphere.center - normal * (overlap * 2);
    sphere.center = { newPosA.x,newPosA.y,newPosA.z };

    if (dot < 0)
    {
        if(velocity.x != 0.f)
            velocity.x = velocity.x - 2.0f * dot * other->line.normal.x * 0.8f;
        if (velocity.y != 0.f)
            velocity.y = velocity.y - 2.0f * dot * other->line.normal.y * 0.8f;
        if (velocity.z != 0.f)
            velocity.z = velocity.z - 2.0f * dot * other->line.normal.z * 0.8f;

    }
}

void cpu_entity::UpdateWorld(cpu_camera* pCamera, int width, int height)
{
    if (dead)
        return;

    // World
    XMMATRIX matWorld = XMLoadFloat4x4(&transform.GetWorld());

    // Bounding volumes
    if (pMesh)
    {
        // cpu_obb
        obb = pMesh->aabb;
        obb.Transform(matWorld);

        // cpu_aabb
        aabb = obb;

        // cpu_sphere
        sphere = obb;

        // Rectangle (screen)
        XMMATRIX matWVP = matWorld;
        matWVP *= XMLoadFloat4x4(&pCamera->matViewProj);
        pMesh->aabb.ToScreen(box, matWVP, width, height);
    }

    // View
    XMMATRIX matView = XMLoadFloat4x4(&pCamera->matView);
    XMVECTOR pos = XMLoadFloat3(&transform.pos);
    pos = XMVector3TransformCoord(pos, matView);
    XMStoreFloat3(&view, pos);
}

void cpu_entity::Clip(cpu_camera* pCamera, int* pStats)
{
    if (dead || visible == false || pMesh == nullptr)
    {
        clipped = true;
        return;
    }
    if (pCamera->frustum.Intersect(sphere))
    {
        clipped = false;
        return;
    }
    clipped = true;
    if (pStats)
        (*pStats)++;
}
