#include <string>
#include "imgui/imgui.h"
#include <list>
#include <fstream>

enum class LogLevel 
{
    INFO,
    WARNING,
    ERROR
};

struct LogEntry {
    std::string timestamp;
    LogLevel level;
    std::string message;
    bool isGameEvent;
};

class Logger 
{
private:
    static Logger* instance;
    std::list<LogEntry> logList;
    std :: string GetTime();
    void ShowLogs();
    std::string CreateLogString(const LogEntry& entry);
    std:: ofstream logFile;
    void LogToFile(const LogEntry& entry);

    Logger();
    ~Logger();

public:
    static Logger& GetInstance() 
    {
        if (instance == nullptr) 
        {
            instance = new Logger;
        }

        return *instance;
    }

    void LogMessage(const std::string& message, LogLevel level, bool isGameEvent);
    void RenderLogWindow();
};