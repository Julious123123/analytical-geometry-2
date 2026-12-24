#include "math3d.h"
#include <cmath>

Vector3 vector3Add(const Vector3 &first, const Vector3 &second) {
    return {first.x + second.x, first.y + second.y, first.z + second.z};
}

Vector3 vector3Subtract(const Vector3 &first, const Vector3 &second) {
    return {first.x - second.x, first.y - second.y, first.z - second.z};
}

Vector3 vector3Scale(const Vector3 &vector, double scaleFactor) {
    return {vector.x * scaleFactor, vector.y * scaleFactor, vector.z * scaleFactor};
}

double vector3Dot(const Vector3 &first, const Vector3 &second) {
    return first.x * second.x + first.y * second.y + first.z * second.z;
}

Vector3 vector3Cross(const Vector3 &first, const Vector3 &second) {
    return {
        first.y * second.z - first.z * second.y,
        first.z * second.x - first.x * second.z,
        first.x * second.y - first.y * second.x
    };
}

Vector3 vector3Normalize(const Vector3 &vector) {
    double length = std::sqrt(vector3Dot(vector, vector));
    if (length < 0.000001) return vector;

    return vector3Scale(vector, 1.0 / length);
}

Matrix4 matrix4Identity() {
    Matrix4 result = {};
    for (int i = 0; i < 4; i++)
        result.m[i][i] = 1.0;

    return result;
}

Matrix4 matrix4Multiply(const Matrix4 &first, const Matrix4 &second) {
    Matrix4 result = {};
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                result.m[i][j] += first.m[i][k] * second.m[k][j];

    return result;
}

Vector4 matrix4Transform(const Matrix4 &matrix, const Vector4 &vector) {
    Vector4 result;
    result.x = matrix.m[0][0]*vector.x + matrix.m[0][1]*vector.y + matrix.m[0][2]*vector.z + matrix.m[0][3]*vector.w;
    result.y = matrix.m[1][0]*vector.x + matrix.m[1][1]*vector.y + matrix.m[1][2]*vector.z + matrix.m[1][3]*vector.w;
    result.z = matrix.m[2][0]*vector.x + matrix.m[2][1]*vector.y + matrix.m[2][2]*vector.z + matrix.m[2][3]*vector.w;
    result.w = matrix.m[3][0]*vector.x + matrix.m[3][1]*vector.y + matrix.m[3][2]*vector.z + matrix.m[3][3]*vector.w;

    return result;
}

Matrix4 matrix4RotationX(double radians) {
    Matrix4 result = matrix4Identity();
    double cos = std::cos(radians);
    double sin = std::sin(radians);
    
    result.m[1][1] = cos;  
    result.m[1][2] = -sin;
    result.m[2][1] = sin;    
    result.m[2][2] = cos;

    return result;
}

Matrix4 matrix4RotationY(double radians) {
    Matrix4 result = matrix4Identity();
    double cos = std::cos(radians);
    double sin = std::sin(radians);
    
    result.m[0][0] = cos;  
    result.m[0][2] = sin;
    result.m[2][0] = -sin;   
    result.m[2][2] = cos;

    return result;
}

Matrix4 matrix4LookAt(const Vector3 &eye, const Vector3 &target, const Vector3 &worldUp) {
    Vector3 forward = vector3Normalize(vector3Subtract(target, eye));
    Vector3 right = vector3Cross(forward, worldUp);
    
    if (vector3Dot(right, right) < 0.000001) {
        Vector3 reserveUp = {0.0, 0.0, 1.0};
        right = vector3Cross(forward, reserveUp);
    }
    
    right = vector3Normalize(right);
    Vector3 up = vector3Cross(right, forward);

    Matrix4 result = matrix4Identity();
    result.m[0][0] = right.x;    
    result.m[0][1] = right.y;    
    result.m[0][2] = right.z;    
    result.m[0][3] = -vector3Dot(right, eye);
    
    result.m[1][0] = up.x;       
    result.m[1][1] = up.y;       
    result.m[1][2] = up.z;       
    result.m[1][3] = -vector3Dot(up, eye);
    
    result.m[2][0] = -forward.x; 
    result.m[2][1] = -forward.y; 
    result.m[2][2] = -forward.z; 
    result.m[2][3] = vector3Dot(forward, eye);
    
    return result;
}

Matrix4 matrix4Perspective(double fovRadians, double aspect, double nearPlane, double farPlane) {
    Matrix4 result = {};
    double tan = std::tan(fovRadians / 2.0);
    result.m[0][0] = 1.0 / (aspect * tan);
    result.m[1][1] = 1.0 / tan;
    result.m[2][2] = -(farPlane + nearPlane) / (farPlane - nearPlane);
    result.m[2][3] = -(2.0 * farPlane * nearPlane) / (farPlane - nearPlane);
    result.m[3][2] = -1.0;
    
    return result;
}