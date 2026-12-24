#ifndef MATH3D_H
#define MATH3D_H

struct Vector3 { 
    double x, y, z; 
};
struct Vector4 { 
    double x, y, z, w; 
};
struct Matrix4 { 
    double m[4][4]; 
};

Vector3 vector3Add(const Vector3 &first, const Vector3 &second);
Vector3 vector3Subtract(const Vector3 &first, const Vector3 &second);
Vector3 vector3Scale(const Vector3 &vector, double scaleFactor);
double vector3Dot(const Vector3 &first, const Vector3 &second);
Vector3 vector3Cross(const Vector3 &first, const Vector3 &second);
Vector3 vector3Normalize(const Vector3 &vector);

Matrix4 matrix4Identity();
Matrix4 matrix4Multiply(const Matrix4 &first, const Matrix4 &second);
Vector4 matrix4Transform(const Matrix4 &matrix, const Vector4 &vector);
Matrix4 matrix4RotationX(double radians);
Matrix4 matrix4RotationY(double radians);
Matrix4 matrix4LookAt(const Vector3 &eye, const Vector3 &target, const Vector3 &worldUp);
Matrix4 matrix4Perspective(double fovRadians, double aspect, double nearPlane, double farPlane);

#endif