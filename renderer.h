#ifndef RENDERER_H
#define RENDERER_H

#include "math3d.h"
#include "mesh.h"
#include "framebuffer.h"

const int LEVEL_ONE = 1;
const int LEVEL_TWO = 2;

const int IMAGE_WIDTH = 1280;
const int IMAGE_HEIGHT = 960;
const double FOV_DEGREES = 60.0;
const double NEAR_PLANE = 0.1;
const double FAR_PLANE = 100.0;
const double DEPTH_INFINITY = 1.0;
const double CAMERA_COORD_LIMIT = 20.0;

const Vector3 CAMERA_TARGET = {0.0, 0.0, 0.0};
const Vector3 WORLD_UP = {0.0, 1.0, 0.0};
const Color BACKGROUND_COLOR = {20, 20, 30};
const Color WIRE_COLOR = {235, 235, 240};
const Color SOLID_FACE_COLOR = {60, 160, 90};

struct RenderConfig {
    int level, width, height;
    double fovDegrees, nearPlane, farPlane;
    Vector3 cameraPosition, cameraTarget, cameraUp;
    Color wireColor;
    Color faceColor;
};

void renderMesh(Framebuffer &fd, const Mesh &mesh, const Matrix4 &modelMatrix, const RenderConfig &config);
void renderAnimation(const RenderConfig &config, const Mesh &mesh);

#endif