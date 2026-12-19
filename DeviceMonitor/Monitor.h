#pragma once
#include  <atomic>


class Monitor {
private:
    std::atomic <bool> powerOn;
    std::atomic <bool> recording;


public:
    Monitor(bool powerOn, bool recording) {
        this->recording.store(recording);
        this->powerOn.store(powerOn);

    }

    bool isPowerOn() {
        return powerOn.load();
    }

    void setPowerOn(bool powerOn) {
        this->powerOn.store(powerOn);
    }

    bool isRecording() {
        return recording.load();
    }

    void setRecording(bool recording) {
        if (powerOn.load() != true){
            recording = false;
        }
        this->recording.store(recording);
    }


};