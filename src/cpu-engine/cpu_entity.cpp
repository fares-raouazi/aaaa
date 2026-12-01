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
        else if (other->collisionType == AABB || other->collisionType == LINE)
        {
            return IsCollidingBoth(other->aabb, this);
        }
    }

    else if (collisionType == AABB || collisionType == LINE)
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
        else if (other->collisionType == LINE)
        {
            ReactCollisionSphereLine(other);
        }
        else if (other->collisionType == AABB) {
            ReactCollisionSphereAABB(other);
        }
    }

    else if (collisionType == LINE)
    {
        if (other->collisionType == SPHERE)
        {
            other->ReactCollisionSphereLine(this);
        }
    }

    else if (collisionType == AABB) {
        if (other->collisionType == SPHERE)
        {
            other->ReactCollisionSphereAABB(this);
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

    other->transform.pos.x += newX * half;
    other->transform.pos.y += newY * half;
    other->transform.pos.z += newZ * half;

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

void cpu_entity::ReactCollisionSphereLine(cpu_entity* line)
{
    float newX = line->line.normal.x;
    float newY = line->line.normal.y;
    float newZ = line->line.normal.z;

    float nLen = sqrtf(newX * newX + newY * newY + newZ * newZ);
    if (nLen < 1e-6f)
        return;

    newX /= nLen;
    newY /= nLen;
    newZ /= nLen;

    float d = (sphere.center.x - line->line.pos.x) * newX + (sphere.center.y - line->line.pos.y) * newY + (sphere.center.z - line->line.pos.z) * newZ;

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

void cpu_entity::ReactCollisionSphereAABB(cpu_entity* AABB)
{
    Vector3f normal = AABB->GetFace(sphere.center);

    if(normal.x == 0 && normal.y == 0&& normal.z == 0)
        normal = velocity.Normalized();

    // overlap
    float x = std::max(AABB->aabb.min.x, std::min(sphere.center.x, AABB->aabb.max.x));
    float y = std::max(AABB->aabb.min.y, std::min(sphere.center.y, AABB->aabb.max.y));
    float z = std::max(AABB->aabb.min.z, std::min(sphere.center.z, AABB->aabb.max.z));

    float distance = (x - sphere.center.x) * (x - sphere.center.x) + (y - sphere.center.y) * (y - sphere.center.y) + (z - sphere.center.z) * (z - sphere.center.z);

    float overlap = radius * radius - distance;

    if (overlap > 0.f) {
        transform.pos.x -= normal.x * overlap;
        transform.pos.y -= normal.y * overlap;
        transform.pos.z -= normal.z * overlap;
    }   


    // rebond
    Vector3f vn = normal * Vector3f::Dot(velocity, normal);
    Vector3f vt = velocity - vn;
    velocity = (vn * -1) + vt;
}

Vector3f cpu_entity::GetFace(XMFLOAT3 otherPos)
{
    int trueCount = 0;
    XMFLOAT3 pos = transform.pos;

    Vector3f normal;

    if (otherPos.x < pos.x - half) {
        normal = { 1, 0, 0 };
        trueCount++;
    }

    if (otherPos.x > pos.x + half) {
        normal = { -1, 0, 0 };
        trueCount++;
    }

    if (otherPos.y < pos.y - half) {
        normal = { 0, 1, 0 };
        trueCount++;
    }

    if (otherPos.y > pos.y + half) {
        normal = { 0, -1, 0 };
        trueCount++;
    }

    if (otherPos.z < pos.z - half) {
        normal = { 0, 0, 1 };
        trueCount++;
    }

    if (otherPos.z > pos.z + half) {
        normal = { 0, 0, -1 };
        trueCount++;
    }

    if (trueCount > 1)
        normal = { 0, 0, 0 };

    return normal;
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
