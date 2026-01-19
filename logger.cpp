#include "logger.h"
#include "imgui/imgui.h"
#include <iostream>
#include <string>
#include <chrono>
using namespace std::chrono;

Logger* Logger::instance = nullptr;

Logger :: Logger() 
{
    logFile.open("game_log.txt");
}

Logger :: ~Logger() 
{
    if (logFile.is_open()) 
    {
        logFile.close();
    }
}

void Logger :: LogMessage(const std::string& message, LogLevel level, bool isGameEvent = false) 
{
    LogEntry logEntry;
    logEntry.message = message;
    logEntry.level = level;
    logEntry.isGameEvent = isGameEvent;
    logEntry.timestamp = GetTime();

    logList.push_back(logEntry);
    LogToFile(logEntry);
}

void Logger :: ShowLogs() {
    for (const LogEntry& log : logList) {

        std:: string logMessage = CreateLogString(log);

        ImVec4 col;
        switch (log.level) {
            case LogLevel::INFO:    col = ImVec4(1.0f, 1.0f, 1.0f, 1.0f); break;
            case LogLevel::WARNING: col = ImVec4(1.0f, 1.0f, 0.0f, 1.0f); break;
            case LogLevel::ERROR:   col = ImVec4(1.0f, 0.0f, 0.0f, 1.0f); break;
        }
        ImGui :: TextColored(col, "%s", logMessage.c_str());
    }
} 

void Logger::RenderLogWindow() {
        ImGui:: Begin("Game Log");

        if (ImGui::Button("Clear")) {
            logList.clear();
        }

        ImGui :: SameLine();

        if (ImGui::Button("Test Info")) {
            LogMessage("This is a test info message", LogLevel::INFO);
        }

        ImGui :: SameLine();

        if (ImGui::Button("Test Warning")) {
            LogMessage("This is a test warning message", LogLevel::WARNING);
        }

        ImGui :: SameLine();

        if (ImGui::Button("Test Error")) {
            LogMessage("This is a test error message", LogLevel::ERROR);
        }

        ImGui :: Separator();

        ImGui::BeginChild("Log Area");

        ShowLogs();

        ImGui:: SetScrollHereY(1.0f);

        ImGui::EndChild();
        ImGui ::End();
    }

std::string Logger:: CreateLogString(const LogEntry& entry)
    {
        std::string logMessage = "";
        logMessage += "[" + entry.timestamp + "] ";

        switch (entry.level){
        case LogLevel::INFO: logMessage += "[INFO] "; break;
        case LogLevel::WARNING: logMessage += "[WARNING] "; break;
        case LogLevel::ERROR: logMessage += "[ERROR] "; break;
        }

        if (entry.isGameEvent) 
        {
            logMessage += "[GAME] ";
        }

        logMessage += entry.message;
        return logMessage;
    }

std::string Logger::GetTime() 
  {
    auto now = system_clock::now();
    auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;
    std::time_t t = system_clock::to_time_t(now);

    std::tm tm;

    std::ostringstream returnedTime;
    localtime_s(&tm, &t);

    returnedTime 
    <<std::put_time(&tm, "%H:%M:%S") 
    << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return returnedTime.str();
  }

void Logger::LogToFile(const LogEntry& entry) 
{
    logFile << CreateLogString(entry) << std::endl;
}
