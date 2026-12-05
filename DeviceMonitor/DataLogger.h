#pragma once
#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>

class DataLogger {
	private:
		std::ofstream outputFile;

public:
bool openFile(std::string fileName) {
	outputFile.open(fileName);

	if (outputFile.is_open()) {
		outputFile << "Time and Date,Pulse,Oxygen Saturation,Signal,Pulse Alarm,Oxygen Alarm \n";
		return true;
	}
	else {
		return false;
	}

}

void writeMonitorInfo(int pulseRate, int oxygenSat, std::string signalStatus, std::string pulseAlarm, std::string oxygenAlarm) {
	if (outputFile.is_open()) {
		auto currentTime = std::chrono::system_clock::now();
		std::time_t recordTime = std::chrono::system_clock::to_time_t(currentTime);
		std::tm localTime{};
		localtime_s(&localTime, &recordTime);
		outputFile << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") 
			<< "," << pulseRate 
			<< "," << oxygenSat 
			<< "," << signalStatus 
			<< "," << pulseAlarm
			<< "," << oxygenAlarm 
			<< "\n";
	}
}

void closeOutPutFile() {
	if (outputFile.is_open()) {
		outputFile.close();
	}
}
};