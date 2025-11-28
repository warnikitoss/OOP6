#pragma once
#include <string>
#include <fstream>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void on_kill(const std::string& kill_message) = 0;
};

class ConsoleObserver : public Observer {
public:
    void on_kill(const std::string& kill_message) override;
};

class FileObserver : public Observer {
    std::ofstream log_file;
public:
    FileObserver();
    ~FileObserver();
    void on_kill(const std::string& kill_message) override;
};