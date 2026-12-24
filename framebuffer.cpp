#include "framebuffer.h"
#include <cstdio>

Framebuffer createFramebuffer(int width, int height) {
    Framebuffer fd;
    fd.width = width;
    fd.height = height;
    fd.colorBuffer = new Color[width * height];
    fd.depthBuffer = new double[width * height];
    return fd;
}

void destroyFramebuffer(Framebuffer &fd) {
    delete[] fd.colorBuffer;
    delete[] fd.depthBuffer;
    fd.colorBuffer = nullptr;
    fd.depthBuffer = nullptr;
}

void clearFramebuffer(Framebuffer &fd, Color clearColor, double clearDepth) {
    int pixelCount = fd.width * fd.height;
    for (int pixelIndex = 0; pixelIndex < pixelCount; pixelIndex++) {
        fd.colorBuffer[pixelIndex] = clearColor;
        fd.depthBuffer[pixelIndex] = clearDepth;
    }
}

void setPixel(Framebuffer &fd, int pixelX, int pixelY, Color color, double depth) {
    if (pixelX < 0 || pixelX >= fd.width || pixelY < 0 || pixelY >= fd.height) return;
    int index = pixelY * fd.width + pixelX;
    
    if (depth < fd.depthBuffer[index]) {
        fd.depthBuffer[index] = depth;
        fd.colorBuffer[index] = color;
    }
}

int saveFramePPM(const Framebuffer &fd, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) return 0;
    
    fprintf(file, "P6\n%d %d\n255\n", fd.width, fd.height);
    int pixelCount = fd.width * fd.height;

    for (int pixelIndex = 0; pixelIndex < pixelCount; pixelIndex++) {
        fputc(fd.colorBuffer[pixelIndex].r, file);
        fputc(fd.colorBuffer[pixelIndex].g, file);
        fputc(fd.colorBuffer[pixelIndex].b, file);
    }
    fclose(file);

    return 1;
}