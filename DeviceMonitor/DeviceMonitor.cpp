// DeviceMonitor.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <thread>
#include <chrono>
#include <random>
#include <fstream>
#include "Monitor.h"
#include "Signal.h"
#include "PulseRate.h"
#include "Alarms.h"
#include "OxygenSat.h"
#include "DataLogger.h"
#include <string>
#include <functional>


void deviceMonitor(OxygenSat& oxygenSat, Alarms& alarms, PulseRate& pulseRate, Signal& signal, DataLogger& dataLogger, Monitor& monitor) {

    int recordCount = 0;
    dataLogger.openFile("fileName.csv");
    while (recordCount <= 180 && monitor.isPowerOn()) {
        if (signal.isVitalsDetected()) {
            signal.generateSignalQuality();
            pulseRate.generatePulseRate();
            oxygenSat.generateOxygenSat();

            std::cout << "HR: " << pulseRate.getPulseRate() << "\n";
            std::cout << "SpO2: " << oxygenSat.getOxygenSat() << "\n";


            std::string signalStatus = "";
            std::string pulseAlarm = "";
            std::string oxygenAlarm = "";

            if (!signal.isSignalQuality()) {
                signalStatus = "POOR SIGNAL QUALITY";
                std::cout << signalStatus << "\n";
            }

            if (alarms.isCriticalHeartRate(pulseRate.getPulseRate())) {
                pulseAlarm = "CRITICAL HEART RATE";
                std::cout << pulseAlarm << " " << pulseRate.getPulseRate() << "\n";
            }

            else {
                if (alarms.isHighPulseRate(pulseRate.getPulseRate())) {
                    pulseAlarm = "ALARM HIGH HEART RATE";
                    std::cout << pulseAlarm << " " << pulseRate.getPulseRate() << "\n";
                }
                else if (alarms.isLowPulseRate(pulseRate.getPulseRate())) {
                    pulseAlarm = "ALARM LOW HEART RATE";
                    std::cout << pulseAlarm << " " << pulseRate.getPulseRate() << "\n";
                }
            }
            if (alarms.isCriticalOxygenSat(oxygenSat.getOxygenSat())) {
                oxygenAlarm = "CRITICAL OXYGEN SATURATION";
                std::cout << oxygenAlarm << " " << oxygenSat.getOxygenSat() << "\n";

            }
            else {

                if (alarms.isLowOxygenSat(oxygenSat.getOxygenSat())) {
                    oxygenAlarm = "LOW SPO2";
                    std::cout << oxygenAlarm << " " << oxygenSat.getOxygenSat() << "\n";
                }

                else if (alarms.isHighOxygenSat(oxygenSat.getOxygenSat())) {
                    oxygenAlarm = "HIGH SPO2";
                    std::cout << oxygenAlarm << " " << oxygenSat.getOxygenSat() << "\n";
                }
            }
            dataLogger.writeMonitorInfo(pulseRate.getPulseRate(), oxygenSat.getOxygenSat(), signalStatus, pulseAlarm, oxygenAlarm
            );


        }

        recordCount += 1;
        if (recordCount == 20) {
            monitor.setPowerOn(false);
        }

        if (!signal.isVitalsDetected()) {

            std::cout << "Patient Disconnect " << "\n";
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    dataLogger.closeOutPutFile();


    }
    int main()
    {

       /* int lowPulseAlarmLimit;
        int highPulseAlarmLimit;
        int lowOxygenSatLimit;
        int highOxygenSatLimit;*/


        Alarms alarms; 

       /* std::cin >> lowPulseAlarmLimit;
        alarms.setlowPulseAlarmLimit(lowPulseAlarmLimit);

        std::cin >> highPulseAlarmLimit;
        alarms.setHighPulseAlarmLimit(highPulseAlarmLimit);

        std::cin >> lowOxygenSatLimit;
        alarms.setLowOxygenSatLimit(lowOxygenSatLimit);

        std::cin >> highOxygenSatLimit;
        alarms.setHighOxygenSatLimit(highOxygenSatLimit);*/

        PulseRate pulseRate;
        OxygenSat oxygenSat;
        DataLogger dataLogger;
        

        Signal signal(true);
        Monitor monitor = true;

        std::thread deviceMonitorThread(deviceMonitor,
            std::ref(oxygenSat),
            std::ref(alarms),
            std::ref(pulseRate),
            std::ref(signal),
            std::ref(dataLogger),
            std::ref(monitor));

        std::string monitorOff;

        std::cout << "Power off? Yes or No ";
        std::cin >> monitorOff;
        if (monitorOff == "Yes") {
           monitor.setPowerOn(false);
        }


        deviceMonitorThread.join();

        }

   


    

