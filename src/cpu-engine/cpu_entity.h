#pragma once

enum CollisionTag
{
    NONE,

    SPHERE,
    AABB

};


struct cpu_entity : public cpu_object
{
public:
	cpu_mesh* pMesh;
	cpu_transform transform;
	XMFLOAT3 view;
	cpu_material* pMaterial;
	float lifetime;
	ui64 tile;
	cpu_sphere sphere;
	cpu_aabb aabb;
	cpu_obb obb;
	cpu_rectangle box;
	bool clipped;
	byte depth;
	bool visible;
    float radius;
    bool gravity = false;

    XMFLOAT3 velocity = { 0, 0, 0 };

    CollisionTag collisionType;

    bool rigidBody;

public:
	cpu_entity();

    void UpdateCollider();

    XMFLOAT3 GetVelocity() { return velocity; }

    void SetVelocity(XMFLOAT3 newV) { velocity = newV; }

    void AddVelocity(XMFLOAT3 newV) {
        velocity.x += newV.x;
        velocity.y += newV.y;
        velocity.z += newV.z;
    }

    bool GetGravity() const { return gravity; }
    void SetGravity(bool _new) { gravity = _new; }

    void FixedUpdate();

    void SetRadius(float rad) { radius = rad; }

    void SetTag(CollisionTag collision) { collisionType = collision; }
    void SetRigidBody(bool rigid) { rigidBody = rigid; }

    bool IsColliding(cpu_entity* other);

    bool IsCollidingSphere(cpu_entity* other);

    bool IsCollidingRay(cpu_ray ray);

    bool IsCollidingBoth(cpu_aabb aabb, cpu_entity* sphere);

	void UpdateWorld(cpu_camera* pCamera, int width, int height);
	void Clip(cpu_camera* pCamera, int* pStats = nullptr);
};
