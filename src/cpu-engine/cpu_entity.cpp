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

    velocity.x *= 0.995f;
    velocity.y *= 0.995f;
    velocity.z *= 0.995f;
}

bool cpu_entity::IsColliding(cpu_entity* other)
{
    if (other->rigidBody == false || rigidBody == false)
        return false;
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
    float distX = other->sphere.center.x - sphere.center.x;
    float distY = other->sphere.center.y - sphere.center.y;
    float distZ = other->sphere.center.z - sphere.center.z;

    float distSq = distX * distX + distY * distY + distZ * distZ;
    float minDist = radius + other->radius;

    if (distSq >= minDist * minDist)
        return;

    float dist = sqrtf(distSq);
    
    float newX = sphere.center.x;
    float newY = sphere.center.y;
    float newZ = sphere.center.z;
    if (dist > 1e-6f)
    {
        newX = distX / dist;
        newY = distY / dist;
        newZ = distZ / dist;
    }
    else
    {
        dist = 0.0f;
    }

    float half = (minDist - dist) * 0.5f;

    transform.pos.x -= newX * half;
    transform.pos.y -= newY * half;
    transform.pos.z -= newZ * half;
    sphere.center.x -= newX * half;
    sphere.center.y -= newY * half;
    sphere.center.z -= newZ * half;

    other->transform.pos.x += newX * half;
    other->transform.pos.y += newY * half;
    other->transform.pos.z += newZ * half;
    other->sphere.center.x += newX * half;
    other->sphere.center.y += newY * half;
    other->sphere.center.z += newZ * half;

    float rvx = other->velocity.x - velocity.x;
    float rvy = other->velocity.y - velocity.y;
    float rvz = other->velocity.z - velocity.z;

    float velAlongNormal = rvx * newX + rvy * newY + rvz * newZ;

    if (velAlongNormal > 0.0f)
        return;

    const float restitution = 0.6f;
    const float invMassSum = 2.0f;

    float j = -(1.0f + restitution) * velAlongNormal / invMassSum;

    velocity.x -= newX * j;
    velocity.y -= newY * j;
    velocity.z -= newZ * j;

    other->velocity.x += newX * j;
    other->velocity.y += newY * j;
    other->velocity.z += newZ * j;
}

void cpu_entity::ReactCollisionBoth(cpu_entity* other)
{
    if (!IsCollidingBoth(other->aabb, this))
        return;

    float newX = other->line.normal.x;
    float newY = other->line.normal.y;
    float newZ = other->line.normal.z;

    float nLen = sqrtf(newX * newX + newY * newY + newZ * newZ);
    if (nLen < 1e-6f)
        return;

    newX /= nLen;
    newY /= nLen;
    newZ /= nLen;

    float d = (sphere.center.x - other->line.pos.x) * newX + (sphere.center.y - other->line.pos.y) * newY + (sphere.center.z - other->line.pos.z) * newZ;

    float overlap = radius - d;

    if (overlap > 0.0f)
    {
        transform.pos.x += newX * overlap;
        transform.pos.y += newY * overlap;
        transform.pos.z += newZ * overlap;
        sphere.center.x += newX * overlap;
        sphere.center.y += newY * overlap;
        sphere.center.z += newZ * overlap;
    }

    float vn = velocity.x * newX + velocity.y * newY + velocity.z * newZ;
    if (vn < 0.0f)
    {
        float restitution = 0.65f;
        float j = -(1.0f + restitution) * vn;

        velocity.x += newX * j;
        velocity.y += newY * j;
        velocity.z += newZ * j;
    }
}

void cpu_entity::UpdateWorld(cpu_camera* pCamera, int width, int height)
{
    if (dead)
        return;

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
