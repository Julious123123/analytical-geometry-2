#include "renderer.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <iostream>

const int FRAME_COUNT = 120;
const double ROTATION_SPEED_DEGREES = 3.0;
const double TILT_ANGLE_DEGREES = 20.0;
const double PI_VALUE = 3.14159265358979323846;
const double DEGREES_IN_HALF_TURN = 180.0;
const int FILE_NAME_LENGTH = 64;
const int REPORT_EVERY_FRAMES = 30;

static void drawLine(Framebuffer &fd, int startX, int startY, int endX, int endY, Color color) {
    int deltaX = std::abs(endX - startX);
    int deltaY = std::abs(endY - startY);

    int stepX = 1;
    if (startX >= endX) stepX = -1;

    int stepY = 1;
    if (startY >= endY) stepY = -1;

    int accumulatedError = deltaX - deltaY;

    while (true) {
        setPixel(fd, startX, startY, color, 0.0);
        if (startX == endX && startY == endY) break;
        
        int error = 2 * accumulatedError;
        if (error > -deltaY) { 
            accumulatedError -= deltaY; startX += stepX; 
        }
        if (error <  deltaX) { 
            accumulatedError += deltaX; startY += stepY; 
        }
    }
}

static Color applyLighting(const Vector3 &normal, const Vector3 &worldPos, const RenderConfig &config) {
    Vector3 n = vector3Normalize(normal);
    Vector3 toLight = vector3Normalize(vector3Subtract(config.lightPosition, worldPos));
    Vector3 toCamera = vector3Normalize(vector3Subtract(config.cameraPosition, worldPos));
    Vector3 reflected = vector3Subtract(vector3Scale(n, 2.0 * vector3Dot(n, toLight)), toLight);

    double diffuse = std::max(0.0, vector3Dot(n, toLight));
    double specular = 0.0;
    
    if (diffuse > 0.0)
        specular = std::pow(std::max(0.0, vector3Dot(reflected, toCamera)), config.shininess);

    int red = (int)(config.lightAmbient.r * config.materialDiffuse.r / 255.0
                  + diffuse * config.lightDiffuse.r * config.materialDiffuse.r / 255.0
                  + specular * config.lightSpecular.r * config.materialSpecular.r / 255.0);
                  
    int green = (int)(config.lightAmbient.g * config.materialDiffuse.g / 255.0
                    + diffuse * config.lightDiffuse.g * config.materialDiffuse.g / 255.0
                    + specular * config.lightSpecular.g * config.materialSpecular.g / 255.0);

    int blue = (int)(config.lightAmbient.b * config.materialDiffuse.b / 255.0
                   + diffuse * config.lightDiffuse.b * config.materialDiffuse.b / 255.0
                   + specular * config.lightSpecular.b * config.materialSpecular.b / 255.0);

    Color color;
    color.r = (unsigned char)std::clamp(red, 0, 255);
    color.g = (unsigned char)std::clamp(green, 0, 255);
    color.b = (unsigned char)std::clamp(blue, 0, 255);
    return color;
}

static void rasterizeTriangle(Framebuffer &fd, const Vector4 &clip0, const Vector4 &clip1, const Vector4 &clip2,
                              const Vector3 &normal0, const Vector3 &normal1, const Vector3 &normal2,
                              const Vector3 &worldPos0, const Vector3 &worldPos1, const Vector3 &worldPos2,
                              const RenderConfig &config) {
    double invW0 = 1.0 / clip0.w;
    double invW1 = 1.0 / clip1.w;
    double invW2 = 1.0 / clip2.w;

    double ndcX0 = clip0.x * invW0; double ndcY0 = clip0.y * invW0; double ndcZ0 = clip0.z * invW0;
    double ndcX1 = clip1.x * invW1; double ndcY1 = clip1.y * invW1; double ndcZ1 = clip1.z * invW1;
    double ndcX2 = clip2.x * invW2; double ndcY2 = clip2.y * invW2; double ndcZ2 = clip2.z * invW2;

    int screenX0 = (int)((ndcX0 + 1.0) * 0.5 * (config.width - 1));
    int screenY0 = (int)((1.0 - ndcY0) * 0.5 * (config.height - 1));
    int screenX1 = (int)((ndcX1 + 1.0) * 0.5 * (config.width - 1));

    int screenY1 = (int)((1.0 - ndcY1) * 0.5 * (config.height - 1));
    int screenX2 = (int)((ndcX2 + 1.0) * 0.5 * (config.width - 1));
    int screenY2 = (int)((1.0 - ndcY2) * 0.5 * (config.height - 1));

    if (config.level == LEVEL_ONE) {
        drawLine(fd, screenX0, screenY0, screenX1, screenY1, config.wireColor);
        drawLine(fd, screenX1, screenY1, screenX2, screenY2, config.wireColor);
        drawLine(fd, screenX2, screenY2, screenX0, screenY0, config.wireColor);
        return;
    }

    int minX = std::max(0, std::min({screenX0, screenX1, screenX2}));
    int maxX = std::min(config.width - 1, std::max({screenX0, screenX1, screenX2}));
    int minY = std::max(0, std::min({screenY0, screenY1, screenY2}));
    int maxY = std::min(config.height - 1, std::max({screenY0, screenY1, screenY2}));

    double doubleSignArea = (screenY1 - screenY2) * (screenX0 - screenX2) + (screenX2 - screenX1) * (screenY0 - screenY2);
    if (std::fabs(doubleSignArea) < 1.0) return;
    double invDoubleSignArea = 1 / doubleSignArea;

    for (int pixelY = minY; pixelY <= maxY; pixelY++) {
        for (int pixelX = minX; pixelX <= maxX; pixelX++) {
            double bary0 = ((screenY1 - screenY2) * (pixelX - screenX2) + (screenX2 - screenX1) * (pixelY - screenY2)) * invDoubleSignArea;
            double bary1 = ((screenY2 - screenY0) * (pixelX - screenX2) + (screenX0 - screenX2) * (pixelY - screenY2)) * invDoubleSignArea;
            double bary2 = 1.0 - bary0 - bary1;
            if (bary0 < 0.0 || bary1 < 0.0 || bary2 < 0.0) continue;

            double depth = bary0 * ndcZ0 + bary1 * ndcZ1 + bary2 * ndcZ2;

            Color color = config.faceColor;
            if (config.level == LEVEL_THREE) {
                double invWPixel = bary0 * invW0 + bary1 * invW1 + bary2 * invW2;
                double wPixel = 1.0 / invWPixel; 
                double weight0 = bary0 * invW0 * wPixel;
                double weight1 = bary1 * invW1 * wPixel;
                double weight2 = bary2 * invW2 * wPixel;

                Vector3 pixelNormal = vector3Normalize(vector3Add(
                    vector3Add(vector3Scale(normal0, weight0), vector3Scale(normal1, weight1)),
                    vector3Scale(normal2, weight2)));

                Vector3 pixelWorld = vector3Add(
                    vector3Add(vector3Scale(worldPos0, weight0), vector3Scale(worldPos1, weight1)),
                    vector3Scale(worldPos2, weight2));
                color = applyLighting(pixelNormal, pixelWorld, config);
            }

            setPixel(fd, pixelX, pixelY, color, depth);
        }
    }
}

void renderMesh(Framebuffer &fd, const Mesh &mesh, const Matrix4 &modelMatrix, const RenderConfig &config) {
    Matrix4 viewMatrix = matrix4LookAt(config.cameraPosition, config.cameraTarget, config.cameraUp);
    double fovRadians = config.fovDegrees * PI_VALUE / DEGREES_IN_HALF_TURN;

    Matrix4 projMatrix = matrix4Perspective(fovRadians, (double)config.width / config.height, config.nearPlane, config.farPlane);
    Matrix4 mvpMatrix = matrix4Multiply(projMatrix, matrix4Multiply(viewMatrix, modelMatrix));

    for (int triangleIndex = 0; triangleIndex < mesh.triangleCount; triangleIndex++) {
        int index0 = mesh.triangles[triangleIndex].indices[0];
        int index1 = mesh.triangles[triangleIndex].indices[1];
        int index2 = mesh.triangles[triangleIndex].indices[2];

        Vector4 position0 = {mesh.vertices[index0].position.x, mesh.vertices[index0].position.y, mesh.vertices[index0].position.z, 1.0};
        Vector4 position1 = {mesh.vertices[index1].position.x, mesh.vertices[index1].position.y, mesh.vertices[index1].position.z, 1.0};
        Vector4 position2 = {mesh.vertices[index2].position.x, mesh.vertices[index2].position.y, mesh.vertices[index2].position.z, 1.0};

        Vector4 clip0 = matrix4Transform(mvpMatrix, position0);
        Vector4 clip1 = matrix4Transform(mvpMatrix, position1);
        Vector4 clip2 = matrix4Transform(mvpMatrix, position2);
        if (clip0.w <= 0.0 || clip1.w <= 0.0 || clip2.w <= 0.0) continue;

        Vector4 world0 = matrix4Transform(modelMatrix, position0);
        Vector4 world1 = matrix4Transform(modelMatrix, position1);
        Vector4 world2 = matrix4Transform(modelMatrix, position2);

        Vector3 worldPos0 = {world0.x, world0.y, world0.z};
        Vector3 worldPos1 = {world1.x, world1.y, world1.z};
        Vector3 worldPos2 = {world2.x, world2.y, world2.z};

        Vector4 normalVector0 = {mesh.vertices[index0].normal.x, mesh.vertices[index0].normal.y, mesh.vertices[index0].normal.z, 0.0};
        Vector4 normalVector1 = {mesh.vertices[index1].normal.x, mesh.vertices[index1].normal.y, mesh.vertices[index1].normal.z, 0.0};
        Vector4 normalVector2 = {mesh.vertices[index2].normal.x, mesh.vertices[index2].normal.y, mesh.vertices[index2].normal.z, 0.0};

        Vector4 worldNormal0 = matrix4Transform(modelMatrix, normalVector0);
        Vector4 worldNormal1 = matrix4Transform(modelMatrix, normalVector1);
        Vector4 worldNormal2 = matrix4Transform(modelMatrix, normalVector2);

        Vector3 normal0 = {worldNormal0.x, worldNormal0.y, worldNormal0.z};
        Vector3 normal1 = {worldNormal1.x, worldNormal1.y, worldNormal1.z};
        Vector3 normal2 = {worldNormal2.x, worldNormal2.y, worldNormal2.z};

        if (config.level >= LEVEL_TWO) {
            Vector3 faceNormal = vector3Normalize(vector3Cross(
                vector3Subtract(worldPos1, worldPos0), vector3Subtract(worldPos2, worldPos0)));

            Vector3 viewDirection = vector3Normalize(vector3Subtract(config.cameraPosition, worldPos0));
            if (vector3Dot(faceNormal, viewDirection) < 0.0) continue;
        }

        rasterizeTriangle(fd, clip0, clip1, clip2, normal0, normal1, normal2, worldPos0, worldPos1, worldPos2, config);
    }
}

void renderAnimation(const RenderConfig &config, const Mesh &mesh) {
    Framebuffer fd = createFramebuffer(config.width, config.height);
    Matrix4 tiltMatrix = matrix4RotationX(TILT_ANGLE_DEGREES * PI_VALUE / DEGREES_IN_HALF_TURN);
    double totalMilliseconds = 0.0;

    for (int frame = 0; frame < FRAME_COUNT; frame++) {
        auto startTime = std::chrono::steady_clock::now();
        clearFramebuffer(fd, BACKGROUND_COLOR, DEPTH_INFINITY);

        double angle = frame * ROTATION_SPEED_DEGREES * PI_VALUE / DEGREES_IN_HALF_TURN;
        Matrix4 modelMatrix = matrix4Multiply(tiltMatrix, matrix4RotationY(angle));
        renderMesh(fd, mesh, modelMatrix, config);

        char fileName[FILE_NAME_LENGTH];
        snprintf(fileName, FILE_NAME_LENGTH, "frame_%04d.ppm", frame);
        saveFramePPM(fd, fileName);

        totalMilliseconds += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - startTime).count();
        if (frame % REPORT_EVERY_FRAMES == 0) std::cout << "Кадр " << frame << " готов\n";
    }

    std::cout << "Кадров: " << FRAME_COUNT << ", треугольников: " << mesh.triangleCount << ", среднее время: " << totalMilliseconds / FRAME_COUNT << " мс\n";
    destroyFramebuffer(fd);
}
