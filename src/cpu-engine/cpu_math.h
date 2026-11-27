#pragma once

namespace DirectX
{
    struct XMFLOAT3;
}

struct Vector3f
{
    float x = 0.f;
    float y = 0.f;
    float z = 0.f;

    Vector3f() = default;

    Vector3f(const Vector3f&) = default;
    Vector3f(const DirectX::XMFLOAT3& v);
    Vector3f& operator=(const Vector3f&) = default;

    Vector3f(Vector3f&&) = default;
    Vector3f& operator=(Vector3f&&) = default;

    Vector3f operator+(const Vector3f& v) const;
    Vector3f operator-(const Vector3f& v) const;
    Vector3f operator*(const Vector3f& v) const;
    Vector3f operator/(const Vector3f& v) const;

    Vector3f operator+(const DirectX::XMFLOAT3& v) const;
    Vector3f operator-(const DirectX::XMFLOAT3& v) const;
    Vector3f operator*(const DirectX::XMFLOAT3& v) const;
    Vector3f operator/(const DirectX::XMFLOAT3& v) const;
    Vector3f operator=(const DirectX::XMFLOAT3& v) const;
    XMFLOAT3 operator=(const Vector3f& v) const;

    //Vector3f operator=(const Vector3f& v, const DirectX::XMFLOAT3& other);

    Vector3f operator+(const float& f) const;
    Vector3f operator-(const float& f) const;
    Vector3f operator*(const float& f) const;
    Vector3f operator/(const float& f) const;

    Vector3f operator+=(const Vector3f& v);
    Vector3f operator-=(const Vector3f& v);
    Vector3f operator*=(const Vector3f& v);
    Vector3f operator/=(const Vector3f& v);
    bool operator==(const Vector3f& v) const;

    static float Dot(const Vector3f& a, const Vector3f& b);

    float Magnitude() const;
    float MagnitudeSqr() const;

    bool Normalize();
    Vector3f Normalized();

    constexpr Vector3f(float _x, float _y, float _z) noexcept : x(_x), y(_y), z(_z) {}
};

Vector3f operator+(const float& f, const Vector3f& v);
Vector3f operator-(const float& f, const Vector3f& v);
Vector3f operator*(const float& f, const Vector3f& v);
Vector3f operator/(const float& f, const Vector3f& v);

Vector3f operator+(const DirectX::XMFLOAT3& other, const Vector3f& v);
Vector3f operator-(const DirectX::XMFLOAT3& other, const Vector3f& v);
Vector3f operator*(const DirectX::XMFLOAT3& other, const Vector3f& v);
Vector3f operator/(const DirectX::XMFLOAT3& other, const Vector3f& v);

void XMFLOAT3Equal(const XMFLOAT3& v, Vector3f other);

struct cpu_entity;

struct Segment3D
{
    Vector3f a;
    Vector3f b;
};

struct IntersectInfo
{
    bool found;
    Vector3f point;
};

IntersectInfo Intersect(const cpu_entity& c, const Segment3D& s);
