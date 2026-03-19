#include "tentacle.h"
#include <cstddef>
#include <cstdlib>

static inline double clamp(double x, double lo, double hi) {
    return std::max(lo, std::min(x, hi));
}

void simplecontroller(const mjModel* m, mjData* d) {
  if (m->nu == m->nv)
    mju_scl(d->ctrl, d->qvel, -0.1, m->nv);
}

Tentacle::Tentacle(const char* model_path) {
    char error[1000] = "Could not load model";
    model = mj_loadXML(model_path, nullptr, error, 1000);
    if (model == NULL) {
        std::cerr << "Error loading model: " << error << std::endl;
        std::exit(1);
    }

    data = mj_makeData(model);
    mj_forward(model, data);


    buildActuatorTendonMap();
    tendon_target.resize(model->ntendon);

    for (int t = 0; t < model->ntendon; ++t)
        tendon_target[t] = data->ten_length[t];

    mjcb_control = simplecontroller;
}

Tentacle::~Tentacle() {
    mj_deleteModel(model);
    mj_deleteData(data);
}



void Tentacle::buildActuatorTendonMap() {
    act2ten.assign(model->nu, -1);

    for (int a = 0; a < model->nu; ++a) {
        int id = model->actuator_trnid[2*a];
        int trntype = model->actuator_trntype[a];

        if (trntype == mjTRN_TENDON) {
            act2ten[a] = id;
        }
    }
}

int Tentacle::getControlDim() const {
    return model->nu;
}

bool Tentacle::setTendonTarget(const std::string& tendon_name, double length) {
    int tid = mj_name2id(model, mjOBJ_TENDON, tendon_name.c_str());
    if (tid < 0) return false;
    tendon_target[tid] = std::max(0.0, length);
    return true;
}

void Tentacle::setAllTendonTargetsByFactor(double factor) {
    for (int t = 0; t < model->ntendon; ++t) {
        tendon_target[t] = std::max(0.0, data->ten_length[t] * factor);
    }
}

double Tentacle::getTendonTarget(const std::string& tendon_name) const {
    int tid = mj_name2id(model, mjOBJ_TENDON, tendon_name.c_str());
    if (tid < 0) return -1.0;
    return tendon_target[tid];
}

void Tentacle::updateTendonControl() {
    double tentacle_min = 0.0;
    double tentacle_max = 1.0;

    std::random_device rd;
    std::mt19937 gen(rd());  // generador
    std::uniform_real_distribution<double> distribution(tentacle_min, tentacle_max);

    double random_ctrl = distribution(gen);
    std::cout << "Random " << random_ctrl << std::endl;
    for (int a = 0; a < model->nu; ++a) data->ctrl[a] = random_ctrl;

    for (int a = 0; a < model->nu; ++a) {
        int tid = act2ten[a];
        if (tid < 0) continue;

        double L  = data->ten_length[tid];
        double Ld = tendon_target[tid];
        double err = L - Ld;
        double u = 0.0;
        if (err > 0.0) {
            u = kp_len * err;
        }


        double umin = 0.0, umax = 1;
        if (model->actuator_ctrlrange) {
            umin = model->actuator_ctrlrange[2*a + 0];
            umax = model->actuator_ctrlrange[2*a + 1];
        }
        data->ctrl[a] = random_ctrl;
    }
}

void Tentacle::step() {

    updateTendonControl();
    mj_step(model, data);
}

void Tentacle::applyControl(const std::vector<double>& ctrl) {
    if ((int)ctrl.size() != model->nu) {
        std::cerr << "Expected " << model->nu << " control inputs.\n";
        return;
    }
    std::memcpy(data->ctrl, ctrl.data(), ctrl.size() * sizeof(double));
}

void Tentacle::printTendonLengths() const {
    for (int i = 0; i < model->ntendon; ++i) {
        const char* nm = mj_id2name(model, mjOBJ_TENDON, i);
        std::cout << "Tendon " << (nm?nm:std::to_string(i).c_str())
                  << " : L=" << data->ten_length[i]
                  << "  L*=" << tendon_target[i] << "\n";
    }
}

void Tentacle::run(int steps) {
    for (int i = 0; i < steps; ++i) {
        step();
        printTendonLengths();
    }
}
