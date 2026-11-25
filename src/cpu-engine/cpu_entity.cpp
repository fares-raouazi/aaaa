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

void cpu_entity::FixedUpdate()
{
    if (gravity) {
        float gravity = 9.81f;
        velocity.y -= gravity;
    }
    else
        velocity.y = 0;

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

void cpu_entity::UpdateWorld(cpu_camera* pCamera, int width, int height)
{
	if ( dead )
		return;

	// World
	XMMATRIX matWorld = XMLoadFloat4x4(&transform.GetWorld());

	// Bounding volumes
	if ( pMesh )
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
	if ( dead || visible==false || pMesh==nullptr )
	{
		clipped = true;
		return;
	}
	if ( pCamera->frustum.Intersect(sphere) )
	{
		clipped = false;
		return;
	}
	clipped = true;
	if ( pStats )
		(*pStats)++;
}
