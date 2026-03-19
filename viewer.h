#ifndef __VIEWER_H__
#define __VIEWER_H__

#include <mujoco/mujoco.h>
#include <GLFW/glfw3.h>
#include <iostream>

class Viewer {
public:
    // No toma propiedad de model/data (no los libera)
    Viewer(mjModel* m, mjData* d);
    ~Viewer();

    bool isOpen() const;
    void render();     // Dibuja un frame (no avanza la simulación)
    void run();        // Bucle simple: mj_step + render hasta cerrar ventana

private:
    mjModel* model;
    mjData*  data;

    mjvScene   scene{};
    mjvCamera  cam{};
    mjvOption  vopt{};
    mjrContext con{};
    GLFWwindow* window = nullptr;
};

#endif // __VIEWER_H__

