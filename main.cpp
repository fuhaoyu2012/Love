#define GLFW_STATIC
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "shell32.lib")
#define GLFW_STATIC
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>

struct Particle {
    glm::vec2 basePos;
    float size;
    float phase;
};

const int PARTICLE_COUNT = 50000;

std::vector<Particle> particles;

// 心形参数方程
glm::vec2 heartFunction(float t) {
    float x = 16.0f * powf(sinf(t), 3.0f);
    float y = 13.0f * cosf(t)
        - 5.0f * cosf(2.0f * t)
        - 2.0f * cosf(3.0f * t)
        - cosf(4.0f * t);
    return glm::vec2(x, y);
}

void initParticles() {
    std::srand((unsigned int)std::time(nullptr));
    particles.reserve(PARTICLE_COUNT);

    for (int i = 0; i < PARTICLE_COUNT; ++i) {
        float t = ((float)std::rand() / RAND_MAX) * 2.0f * 3.14159265f;
        glm::vec2 pos = heartFunction(t);

        // 缩放
        pos *= 0.025f;

        // 加厚度（让心形变成粒子云而不是一根线）
        float angle = ((float)std::rand() / RAND_MAX) * 2.0f * 3.14159265f;
        float radius = ((float)std::rand() / RAND_MAX) * 0.04f;
        pos.x += cosf(angle) * radius;
        pos.y += sinf(angle) * radius;

        Particle p;
        p.basePos = pos;
        p.size = 1.0f + ((float)std::rand() / RAND_MAX) * 2.5f;
        p.phase = ((float)std::rand() / RAND_MAX) * 1000.0f;
        particles.push_back(p);
    }
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW\n";
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(800, 800, "Heart Particle", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // 设置正交投影（2D）
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);  // 加法混合，发光效果
    glPointSize(2.0f);

    initParticles();

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GLFW_TRUE);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glBegin(GL_POINTS);
        for (const auto& p : particles) {
            float time = (float)glfwGetTime();
            float flicker = 0.5f + 0.5f * sinf(time * 2.5f + p.phase);

            // 粉色/紫色
            float r = 1.0f;
            float g = 0.15f + 0.25f * flicker;
            float b = 0.6f + 0.4f * flicker;
            float a = 0.5f + 0.3f * flicker;

            // 轻微抖动
            float dx = (0.5f - ((float)std::rand() / RAND_MAX)) * 0.002f;
            float dy = (0.5f - ((float)std::rand() / RAND_MAX)) * 0.002f;

            glColor4f(r, g, b, a);
            glVertex2f(p.basePos.x + dx, p.basePos.y + dy);
        }
        glEnd();

        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
}