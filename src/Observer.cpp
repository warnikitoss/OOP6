#include "Observer.h"
#include <iostream>

void ConsoleObserver::on_kill(const std::string& kill_message) {
    std::cout << kill_message << std::endl;
}

FileObserver::FileObserver() {
    log_file.open("log.txt", std::ios::app);
}

FileObserver::~FileObserver() {
    if (log_file.is_open()) {
        log_file.close();
    }
}

void FileObserver::on_kill(const std::string& kill_message) {
    if (log_file.is_open()) {
        log_file << kill_message << std::endl;
    }
}