#include "pch.h"
#include "cpu_math.h"

Vector3f::Vector3f(const DirectX::XMFLOAT3& v)
{
    x = v.x;
    y = v.y;
    z = v.z;
}

Vector3f Vector3f::operator+(const Vector3f& v) const
{
    Vector3f newVector = { x + v.x, y + v.y, z + v.z };
    return newVector;
}

Vector3f Vector3f::operator-(const Vector3f& v) const
{
    Vector3f newVector = { x - v.x, y - v.y, z - v.z };
    return newVector;
}

Vector3f Vector3f::operator*(const Vector3f& v) const
{
    Vector3f newVector = { x * v.x, y * v.y, z * v.z };
    return newVector;
}

Vector3f Vector3f::operator/(const Vector3f& v) const
{
    Vector3f newVector = { x / v.x, y / v.y, z / v.z };
    return newVector;
}

Vector3f Vector3f::operator+(const XMFLOAT3& v) const
{
    Vector3f newVector = { x + v.x, y + v.y, z + v.z };
    return newVector;
}

Vector3f Vector3f::operator-(const XMFLOAT3& v) const
{
    Vector3f newVector = { x - v.x, y - v.y, z - v.z };
    return newVector;
}

Vector3f Vector3f::operator*(const XMFLOAT3& v) const
{
    Vector3f newVector = { x * v.x, y * v.y, z * v.z };
    return newVector;
}

Vector3f Vector3f::operator/(const XMFLOAT3& v) const
{
    Vector3f newVector = { x / v.x, y / v.y, z / v.z };
    return newVector;
}

Vector3f Vector3f::operator=(const DirectX::XMFLOAT3& v) const
{
    Vector3f newVector = *this;
    newVector.x = v.x;
    newVector.y = v.y;
    newVector.z = v.z;
    return newVector;
}
XMFLOAT3 Vector3f::operator=(const Vector3f& v) const
{
    XMFLOAT3 newVector = { 0,0,0 };
    newVector.x = v.x;
    newVector.y = v.y;
    newVector.z = v.z;
    return newVector;
}

Vector3f Vector3f::operator+(const float& f) const
{
    Vector3f newVector = { x + f, y + f, z + f };
    return newVector;
}

Vector3f Vector3f::operator-(const float& f) const
{
    Vector3f newVector = { x - f, y - f, z - f };
    return newVector;
}

Vector3f Vector3f::operator*(const float& f) const
{
    Vector3f newVector = { x * f, y * f, z * f};
    return newVector;
}

Vector3f Vector3f::operator/(const float& f) const
{
    Vector3f newVector = { x / f, y / f, z / f };
    return newVector;
}

Vector3f Vector3f::operator+=(const Vector3f& v)
{
    x += v.x;
    y += v.y;
    z += v.z;
    return { x, y, z };
}

Vector3f Vector3f::operator-=(const Vector3f& v)
{
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return { x, y, z };
}

Vector3f Vector3f::operator*=(const Vector3f& v)
{
    x *= v.x;
    y *= v.y;
    z *= v.z;
    return { x, y, z };
}

Vector3f Vector3f::operator/=(const Vector3f& v)
{
    x /= v.x;
    y /= v.y;
    z /= v.z;
    return { x, y, z };
}

bool Vector3f::operator==(const Vector3f& v) const
{
    return (x == v.x && y == v.y && z == v.z);
}

float Vector3f::Dot(const Vector3f& a, const Vector3f& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

float Vector3f::Magnitude() const
{
    return sqrt(MagnitudeSqr());
}

float Vector3f::MagnitudeSqr() const
{
    return (x * x + y * y + z * z);
}

bool Vector3f::Normalize()
{
    const float length = Magnitude();

    if (length == 0.f || std::isfinite(length) == false)
        return false;

    x /= length;
    y /= length;
    z /= length;

    return true;
}

Vector3f Vector3f::Normalized()
{
    Vector3f willNormalize = *this;
    willNormalize.Normalize();
    return willNormalize;
}

IntersectInfo Intersect(const cpu_entity& c, const Segment3D& s)
{
    IntersectInfo info = { false };

    Vector3f AE = s.b - s.a;
    Vector3f direction = AE.Normalized();
    Vector3f AB = c.transform.pos - s.a;

    float distanceAC = Vector3f::Dot(AB, direction);
    Vector3f C = s.a + (distanceAC * direction);
    Vector3f BC = C - c.transform.pos;

    float radiusSqr = c.pMesh->radius * c.pMesh->radius;
    float lenghtSqrBC = BC.MagnitudeSqr();

    if (lenghtSqrBC > radiusSqr)
        return info;

    float decalage = sqrt(radiusSqr - lenghtSqrBC);
    float distance = distanceAC - decalage;
    float distanceSqr = distance * distance;

    if (distance < 0.f || distanceSqr > AE.MagnitudeSqr())
        return info;

    info.point = s.a + direction * distance;
    info.found = true;

    return info;
}

Vector3f operator+(const float& f, const Vector3f& v)
{
    return v + f;
}

Vector3f operator-(const float& f, const Vector3f& v)
{
    Vector3f newVector = { f - v.x, f - v.y, f - v.z };
    return newVector;
}

Vector3f operator*(const float& f, const Vector3f& v)
{
    return v * f;
}

Vector3f operator/(const float& f, const Vector3f& v)
{
    Vector3f newVector = { f / v.x , f / v.y, f / v.z };
    return newVector;
}

Vector3f operator+(const DirectX::XMFLOAT3& other, const Vector3f& v)
{
    return v + other;
}

Vector3f operator-(const DirectX::XMFLOAT3& other, const Vector3f& v)
{
    Vector3f subVector = { other.x - v.x, other.y - v.y, other.z - v.z };
    return subVector;
}

Vector3f operator*(const DirectX::XMFLOAT3& other, const Vector3f& v)
{
    return v * other;
}

Vector3f operator/(const DirectX::XMFLOAT3& other, const Vector3f& v)
{
    Vector3f diviseVector = { other.x / v.x, other.y / v.y, other.z / v.z };
    return diviseVector;
}

void XMFLOAT3Equal(const XMFLOAT3& v, Vector3f other)
{
    XMFLOAT3 vM = { other.x, other.y, other.z };
    XMVECTOR vPos = DirectX::XMLoadFloat3(&vM);
    XMFLOAT3& newV = const_cast<XMFLOAT3&>(v);
    DirectX::XMStoreFloat3(&newV, vPos);

    const_cast<XMFLOAT3&>(v) = newV;
}
