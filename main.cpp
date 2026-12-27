#include <iostream>
#include <cmath>

#include "math3d.h"
#include "mesh.h"
#include "renderer.h"

int main() {
    int level = 0;
    double size = 0;
    std::cout << "1 - каркас \n2 - непрозрачный \n3 - освещение \n";
    if (!(std::cin >> level) || level < LEVEL_ONE || level > LEVEL_THREE) {
        std::cout << "Некорректный уровень\n";
        return 1;
    }

    std::cout << "Размер стороны куба [" << MIN_SIZE << "," << MAX_SIZE << "]\n";
    if (!(std::cin >> size) || size < MIN_SIZE || size > MAX_SIZE) {
        std::cout << "Некорректный размер\n";
        return 1;
    }
    size = size / 2;

    Vector3 camera;
    std::cout << "Камера (X Y Z) [-" << CAMERA_COORD_LIMIT << ", " << CAMERA_COORD_LIMIT << "]: ";
    if (!(std::cin >> camera.x >> camera.y >> camera.z) ||
        std::fabs(camera.x) > CAMERA_COORD_LIMIT ||
        std::fabs(camera.y) > CAMERA_COORD_LIMIT ||
        std::fabs(camera.z) > CAMERA_COORD_LIMIT ||
        vector3Dot(camera, camera) < 0.000001) {
        std::cout << "Некорректная камера\n";
        return 1;
    }

    Vector3 light = DEFAULT_LIGHT_POSITION;
    if (level == LEVEL_THREE) {
        std::cout << "Свет (X Y Z) [-" << LIGHT_COORD_LIMIT << ", " << LIGHT_COORD_LIMIT << "]: ";
        if (!(std::cin >> light.x >> light.y >> light.z) ||
            std::fabs(light.x) > LIGHT_COORD_LIMIT ||
            std::fabs(light.y) > LIGHT_COORD_LIMIT ||
            std::fabs(light.z) > LIGHT_COORD_LIMIT) {
            std::cout << "Некорректный свет\n";
            return 1;
        }
    }

    RenderConfig config;
    config.width = IMAGE_WIDTH;
    config.height = IMAGE_HEIGHT;
    config.fovDegrees = FOV_DEGREES;
    config.nearPlane = NEAR_PLANE;
    config.farPlane = FAR_PLANE;
    config.cameraPosition = camera;
    config.cameraTarget = CAMERA_TARGET;
    config.cameraUp = WORLD_UP;
    config.lightPosition = light;
    config.lightAmbient = LIGHT_AMBIENT;
    config.lightDiffuse = LIGHT_DIFFUSE;
    config.lightSpecular = LIGHT_SPECULAR;
    config.materialDiffuse = MATERIAL_DIFFUSE;
    config.materialSpecular = MATERIAL_SPECULAR;
    config.shininess = MATERIAL_SHININESS;
    config.wireColor = WIRE_COLOR;
    config.faceColor = SOLID_FACE_COLOR;

    if (level == LEVEL_ONE) {
        config.level = LEVEL_ONE;
    }

    if (level == LEVEL_TWO) {
        config.level = LEVEL_TWO;
        config.faceColor = SOLID_FACE_COLOR;
    }

    if (level == LEVEL_THREE) {
        config.level = LEVEL_THREE;
        config.faceColor = MATERIAL_DIFFUSE;
    }

    Mesh mesh = createCubeMesh(size);
    computeVertexNormals(mesh);
    renderAnimation(config, mesh);
    destroyMesh(mesh);

    std::cout << "magick -delay 5 -loop 0 frame_*.ppm animation.gif" << std::endl;
    return 0;
}