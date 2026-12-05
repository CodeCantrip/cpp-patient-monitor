#pragma once
#include <random>
class Signal {
private:
    bool vitalsDetected;
    bool signalQuality;


public:
    Signal(bool vitalsDetected) {
        this->vitalsDetected = vitalsDetected;
        generateSignalQuality();
   
    
    }

    void generateSignalQuality() {
        static std::random_device rd;
        static std::mt19937 gen(rd());

        std::bernoulli_distribution dist(0.90);

        signalQuality = dist(gen);
    }

    bool isVitalsDetected() {
        return vitalsDetected;
    }

    bool isSignalQuality() {
        return signalQuality;
    }

    void setVitalsDetected(bool vitalsDetected) {
        this->vitalsDetected = vitalsDetected;
    }
};
