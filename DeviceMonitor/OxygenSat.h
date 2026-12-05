#pragma once
#include <random>

class OxygenSat {
private:
    int oxygenSat;
    int stateDuration;
    enum oxygenSatState { stableSat, recoveringSat, dropSat };
    oxygenSatState currentOxygenSat = oxygenSatState::stableSat;

public:

    OxygenSat() {
        static std::random_device rd;
        static std::mt19937 generator(rd());

        std::uniform_int_distribution<int> distribution(70, 100);
        std::uniform_int_distribution<int> distribution2(10, 30);

        oxygenSat = distribution(generator);
        stateDuration = distribution2(generator);
    }
        
    

    void generateOxygenSat() {

        static std::random_device rd;
        static std::mt19937 generator(rd());
        

        if (currentOxygenSat == oxygenSatState::stableSat) {
            std::uniform_int_distribution<int> distributionStable(-1, 1);
            oxygenSat += distributionStable(generator);
        }

        else if (currentOxygenSat == oxygenSatState::recoveringSat) {
            std::uniform_int_distribution<int> distributionRecover(0, 2);
            oxygenSat += distributionRecover(generator);
        }

        else if (currentOxygenSat == oxygenSatState::dropSat) {
            std::uniform_int_distribution<int> distributionDrop(-2, 0);
            oxygenSat += distributionDrop(generator);
        }
        
        if (oxygenSat > 100) {
            oxygenSat = 100;
        }

        else if (oxygenSat < 0) {
            oxygenSat = 0;
        }

       
        stateDuration--;
        if(stateDuration <=0){
            std::uniform_int_distribution<int> distribution2(10, 30);
            stateDuration = distribution2(generator);

            std::uniform_int_distribution<int> distribution3(0, 2);
            currentOxygenSat = static_cast<oxygenSatState>(distribution3(generator));
        }

    }


    int getOxygenSat() {
        return oxygenSat;
    }
};

