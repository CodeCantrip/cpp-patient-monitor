#pragma once
#include <random>

class PulseRate {
private:
    int pulseRate;
    int stateDurationPulse;
    enum pulseRateState { stablePulse, increasingPulse, decreasingPulse };
    pulseRateState currentPulseRate = pulseRateState::stablePulse;


public:
    PulseRate() {
        static std::random_device rd;
        static std::mt19937 generator(rd());

        std::uniform_int_distribution<int> distributionPulse(20, 170);
        std::uniform_int_distribution<int> distributionPulse2(10, 30);

        pulseRate = distributionPulse(generator);
        stateDurationPulse = distributionPulse2(generator);
    }
    

    void generatePulseRate() {

        static std::random_device rd;
        static std::mt19937 generator(rd());


        if (currentPulseRate == pulseRateState::stablePulse) {
            std::uniform_int_distribution<int> distributionStablePulse(-1, 1);
            pulseRate += distributionStablePulse(generator);
        }

        else if (currentPulseRate == pulseRateState::increasingPulse) {
            std::uniform_int_distribution<int> distributionIncreasing(0, 2);
            pulseRate += distributionIncreasing(generator);
        }

        else if (currentPulseRate == pulseRateState::decreasingPulse) {
            std::uniform_int_distribution<int> distributionDecreasing(-2, 0);
            pulseRate += distributionDecreasing(generator);
        }

        if (pulseRate >  170) {
            pulseRate = 170;
        }

        else if (pulseRate < 0) {
            pulseRate = 0;
        }

        stateDurationPulse--;
        if (stateDurationPulse <= 0) {
            std::uniform_int_distribution<int> distributionPulseDuration(10, 30);
            stateDurationPulse = distributionPulseDuration(generator);

            std::uniform_int_distribution<int> distributionPulseChange(0, 2);
            currentPulseRate = static_cast<pulseRateState>(distributionPulseChange(generator));
        }

    }

    int getPulseRate() {
        return pulseRate;
    }

};