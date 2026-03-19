#include "tentacle.h"
#include "viewer.h"
#include <vector>
#include <thread>
#include <chrono>
#include <iostream>

int main() {

    Tentacle tentacle(MODEL_PATH);

    tentacle.setAllTendonTargetsByFactor(0.98);
    tentacle.setKP(.50);

    Viewer viewer(tentacle.rawModel(), tentacle.rawData());

    // 8 pasos por frame con dt=0.002 ≈ 60Hz tiempo real
    const int steps_per_frame = 3;

    while (viewer.isOpen()) {
        for (int k = 0; k < steps_per_frame; ++k)
            tentacle.step();
        viewer.render();
    }

    return 0;
}
