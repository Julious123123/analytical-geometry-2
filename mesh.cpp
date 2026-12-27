#include "mesh.h"

Mesh createCubeMesh(double size) {
    double halfSize = size;
    Mesh mesh;
    mesh.vertexCount = 8;
    mesh.triangleCount = 12;
    mesh.vertices = new Vertex[mesh.vertexCount];
    mesh.triangles = new Triangle[mesh.triangleCount];

    double coordinates[8][3] = {
        {-halfSize, -halfSize, -halfSize}, {halfSize, -halfSize, -halfSize},
        { halfSize,  halfSize, -halfSize}, {-halfSize,  halfSize, -halfSize},
        {-halfSize, -halfSize,  halfSize}, {halfSize, -halfSize,  halfSize},
        { halfSize,  halfSize,  halfSize}, {-halfSize,  halfSize,  halfSize}
    };

    for (int vertexIndex = 0; vertexIndex < 8; vertexIndex++) {
        mesh.vertices[vertexIndex].position.x = coordinates[vertexIndex][0];
        mesh.vertices[vertexIndex].position.y = coordinates[vertexIndex][1];
        mesh.vertices[vertexIndex].position.z = coordinates[vertexIndex][2];
        mesh.vertices[vertexIndex].normal.x = 0.0;
        mesh.vertices[vertexIndex].normal.y = 0.0;
        mesh.vertices[vertexIndex].normal.z = 0.0;
    }

    int indices[12][3] = {
        {0, 3, 2}, {0, 2, 1},
        {4, 5, 6}, {4, 6, 7},
        {0, 4, 7}, {0, 7, 3},
        {1, 2, 6}, {1, 6, 5},
        {3, 7, 6}, {3, 6, 2},
        {1, 5, 4}, {1, 4, 0}
    };

    for (int triangleIndex = 0; triangleIndex < 12; triangleIndex++) {
        mesh.triangles[triangleIndex].indices[0] = indices[triangleIndex][0];
        mesh.triangles[triangleIndex].indices[1] = indices[triangleIndex][1];
        mesh.triangles[triangleIndex].indices[2] = indices[triangleIndex][2];
    }

    return mesh;
}

void computeVertexNormals(Mesh &mesh) {
    for (int vertexIndex = 0; vertexIndex < mesh.vertexCount; vertexIndex++) {
        mesh.vertices[vertexIndex].normal.x = 0.0;
        mesh.vertices[vertexIndex].normal.y = 0.0;
        mesh.vertices[vertexIndex].normal.z = 0.0;
    }

    for (int face = 0; face < mesh.triangleCount; face += 2) {
        int i0 = mesh.triangles[face].indices[0];
        int i1 = mesh.triangles[face].indices[1];
        int i2 = mesh.triangles[face].indices[2];

        Vector3 p0 = mesh.vertices[i0].position;
        Vector3 p1 = mesh.vertices[i1].position;
        Vector3 p2 = mesh.vertices[i2].position;
        Vector3 faceNormal = vector3Cross(vector3Subtract(p1, p0), vector3Subtract(p2, p0));

        mesh.vertices[i0].normal = vector3Add(mesh.vertices[i0].normal, faceNormal);
        mesh.vertices[i1].normal = vector3Add(mesh.vertices[i1].normal, faceNormal);
        mesh.vertices[i2].normal = vector3Add(mesh.vertices[i2].normal, faceNormal);

        for (int corner = 0; corner < 3; corner++) {
            int candidate = mesh.triangles[face + 1].indices[corner];
            if (candidate != i0 && candidate != i1 && candidate != i2) {
                mesh.vertices[candidate].normal = vector3Add(mesh.vertices[candidate].normal, faceNormal);
            }
        }
    }

    for (int vertexIndex = 0; vertexIndex < mesh.vertexCount; vertexIndex++) {
        mesh.vertices[vertexIndex].normal = vector3Normalize(mesh.vertices[vertexIndex].normal);
    }
}

void destroyMesh(Mesh &mesh) {
    delete[] mesh.vertices;
    delete[] mesh.triangles;
    mesh.vertices = nullptr;
    mesh.triangles = nullptr;
    mesh.vertexCount = 0;
    mesh.triangleCount = 0;
}
