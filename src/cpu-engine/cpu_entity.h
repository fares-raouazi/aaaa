#pragma once
#include "cpu_math.h"
#include "cpu_line.h"
enum CollisionTag
{
    NONE,

    SPHERE,
    AABB,
    LINE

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
    float speed = 0.0f;
    float radius;
    float half;

    bool gravity = false;
    cpu_line line;
    Vector3f velocity = { 0, 0, 0 };
    XMFLOAT3 previousPos = { 0, 0, 0 };
    CollisionTag collisionType;

    float mass;
    bool rigidBody = false;

public:
    cpu_entity();

    void UpdateCollider();

    Vector3f GetVelocity() { return velocity; }

    void CalculSpeed();

    void SetVelocity(Vector3f newV) { velocity = newV; }

    void AddVelocity(Vector3f newV) {
        velocity.x += newV.x;
        velocity.y += newV.y;
        velocity.z += newV.z;
    }

    bool GetGravity() const { return gravity; }
    void SetGravity(bool _new) { gravity = _new; }

    void SetMass(float m) { mass = m; }

    void FixedUpdate();

    void SetRadius(float rad) { radius = rad; }

    void SetTag(CollisionTag collision) { collisionType = collision; }
    void SetRigidBody(bool rigid) { rigidBody = rigid; }

    bool IsColliding(cpu_entity* other);
    bool IsCollidingSphere(cpu_entity* other);
    bool IsCollidingRay(cpu_ray ray);
    bool IsCollidingBoth(cpu_aabb aabb, cpu_entity* sphere);

    void ReactCollision(cpu_entity* other);
    void ReactCollisionSphere(cpu_entity* other);
    void ReactCollisionSphereLine(cpu_entity* line);
    void ReactCollisionSphereAABB(cpu_entity* AABB);

    Vector3f GetFace(XMFLOAT3 pos);

    void UpdateWorld(cpu_camera* pCamera, int width, int height);
    void Clip(cpu_camera* pCamera, int* pStats = nullptr);
};
