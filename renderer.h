#ifndef RENDERER_H
#define RENDERER_H

#include "math3d.h"
#include "mesh.h"
#include "framebuffer.h"

const int LEVEL_ONE = 1;
const int LEVEL_TWO = 2;
const int LEVEL_THREE = 3;

const int IMAGE_WIDTH = 1280;
const int IMAGE_HEIGHT = 960;
const double FOV_DEGREES = 60.0;
const double NEAR_PLANE = 0.1;
const double FAR_PLANE = 100.0;
const double DEPTH_INFINITY = 1.0;
const double CAMERA_COORD_LIMIT = 20.0;
const double LIGHT_COORD_LIMIT = 20.0;

const Vector3 CAMERA_TARGET = {0.0, 0.0, 0.0};
const Vector3 WORLD_UP = {0.0, 1.0, 0.0};
const Vector3 DEFAULT_LIGHT_POSITION = {5.0, 5.0, 5.0};
const Color BACKGROUND_COLOR = {20, 20, 30};
const Color WIRE_COLOR = {235, 235, 240};
const Color SOLID_FACE_COLOR = {120, 160, 90};

const Color LIGHT_AMBIENT = {60, 60, 60};
const Color LIGHT_DIFFUSE = {190, 190, 190};
const Color LIGHT_SPECULAR = {170, 170, 170};
const Color MATERIAL_DIFFUSE = {30, 150, 235};
const Color MATERIAL_SPECULAR = {160, 160, 160};
const double MATERIAL_SHININESS = 32.0;

struct RenderConfig {
    int level, width, height;
    double fovDegrees, nearPlane, farPlane;
    Vector3 cameraPosition, cameraTarget, cameraUp;
    Vector3 lightPosition;
    Color lightAmbient, lightDiffuse, lightSpecular;
    Color materialDiffuse, materialSpecular;
    double shininess;
    Color wireColor;
    Color faceColor;
};

void renderMesh(Framebuffer &fd, const Mesh &mesh, const Matrix4 &modelMatrix, const RenderConfig &config);
void renderAnimation(const RenderConfig &config, const Mesh &mesh);

#endif