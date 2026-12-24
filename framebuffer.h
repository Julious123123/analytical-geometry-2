#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

struct Color {
    unsigned char r, g, b;
};

struct Framebuffer {
    int width, height;
    Color *colorBuffer;
    double *depthBuffer;
};

Framebuffer createFramebuffer(int width, int height);
void destroyFramebuffer(Framebuffer &fd);
void clearFramebuffer(Framebuffer &fd, Color clearColor, double clearDepth);
void setPixel(Framebuffer &fd, int pixelX, int pixelY, Color color, double depth);
int saveFramePPM(const Framebuffer &fd, const char *filename);

#endif