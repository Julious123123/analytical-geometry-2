#ifndef MESH_H
#define MESH_H

#include "math3d.h"

const double MIN_SIZE = 1.0;
const double MAX_SIZE = 6.0;

struct Vertex {
    Vector3 position;
    Vector3 normal;
};

struct Triangle {
    int indices[3];
};

struct Mesh {
    Vertex *vertices;
    Triangle *triangles;
    int vertexCount;
    int triangleCount;
};

Mesh createCubeMesh(double size);
void computeVertexNormals(Mesh &mesh);
void destroyMesh(Mesh &mesh);

#endif