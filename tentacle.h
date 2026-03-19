#ifndef __TENTACLE_H__
#define __TENTACLE_H__

#include <mujoco/mujoco.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <cstring>
#include <unordered_map>
#include <string>
#include <cstdlib>
#include <random>
#include <algorithm>

#define MODEL_PATH "./mj_octopus_model/world.xml"

class Tentacle {
public:
    Tentacle(const char*);
    ~Tentacle();

    void step();
    void applyControl(const std::vector<double>&);
    void printTendonLengths() const;
    void run(int);
    int  getControlDim() const;
    // === Viewer helpers
    mjModel* rawModel() const { return model; }
    mjData*  rawData()  const { return data;  }

    // === Control de tendones ===
    void setKP(double kp) { kp_len = kp; }
    // Fija target por nombre de tendón (longitud en metros)
    bool setTendonTarget(const std::string& tendon_name, double length);
    // Fija target de TODOS los tendones a una fracción de su longitud actual (p.ej. 0.95 = 5% más corto)
    void setAllTendonTargetsByFactor(double factor);
    // Consulta targets
    double getTendonTarget(const std::string& tendon_name) const;

private:
    // Internos
    void buildActuatorTendonMap();   // mapa actuador -> tendon
    void updateTendonControl();      // calcula data->ctrl a partir de targets

    mjModel* model = nullptr;
    mjData*  data  = nullptr;

    // Control
    double kp_len = 1000.0;  // ganancia P sobre error de longitud (ajústala)
    std::vector<int> act2ten;          // id de tendón por actuador (o -1 si no aplica)
    std::vector<double> tendon_target; // longitud objetivo por tendón (size = m->ntendon)
};

#endif
