#include "viewer.h"

Viewer::Viewer(mjModel* m, mjData* d) : model(m), data(d) {
    // (Opcional) En Wayland a veces ayuda forzar X11:
    // glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return;
    }

    // Crea ventana y contexto
    glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);
    window = glfwCreateWindow(1200, 900, "MuJoCo Viewer", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);  // vsync

    // Estructuras de visualización MuJoCo
    mjv_defaultCamera(&cam);
    cam.distance = 3.5;
    mjv_defaultOption(&vopt);
    mjv_defaultScene(&scene);
    mjr_defaultContext(&con);

    // Reservar escena y contexto de render
    mjv_makeScene(model, &scene, 1000);
    mjr_makeContext(model, &con, mjFONTSCALE_150);

    // Cámara libre por defecto
    cam.type = mjCAMERA_FREE;
}

Viewer::~Viewer() {
    if (window) {
        mjv_freeScene(&scene);
        mjr_freeContext(&con);
        glfwDestroyWindow(window);
        glfwTerminate();
    }
}

bool Viewer::isOpen() const {
    return window && !glfwWindowShouldClose(window);
}

void Viewer::render() {
    if (!window) return;

    // Actualiza escena
    mjv_updateScene(model, data, &vopt, nullptr, &cam, mjCAT_ALL, &scene);

    // Viewport según framebuffer (HiDPI friendly)
    int fbw = 0, fbh = 0;
    glfwGetFramebufferSize(window, &fbw, &fbh);
    mjrRect viewport{0, 0, fbw, fbh};

    // Render
    mjr_render(viewport, &scene, &con);

    // Intercambio y eventos
    glfwSwapBuffers(window);
    glfwPollEvents();
}

void Viewer::run() {
    if (!window) return;

    while (isOpen()) {
        // Avanza física un paso
        mj_step(model, data);

        // Dibuja
        render();

        // Salir con ESC
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            break;
    }
}
