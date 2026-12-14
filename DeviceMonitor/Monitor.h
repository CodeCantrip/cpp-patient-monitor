#pragma once
#include  <atomic>


class Monitor {
private:
    std::atomic <bool> powerOn;


public:
    Monitor(bool powerOn) {
        this->powerOn.store(powerOn);

    }

    bool isPowerOn() {
        return powerOn.load();
    }

    void setPowerOn(bool powerOn) {
        this->powerOn.store(powerOn);
    }


};