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
    }

    // Обход против часовой стрелки при взгляде снаружи: векторное произведение
    // рёбер даёт внешнюю нормаль, нужную отсечению невидимых граней.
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

void destroyMesh(Mesh &mesh) {
    delete[] mesh.vertices;
    delete[] mesh.triangles;
    mesh.vertices = nullptr;
    mesh.triangles = nullptr;
    mesh.vertexCount = 0;
    mesh.triangleCount = 0;
}