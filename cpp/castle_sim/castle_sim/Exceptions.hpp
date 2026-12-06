#pragma once
#include <stdexcept>
#include <string>

class BarracksFullException : public std::runtime_error
{
public:
    BarracksFullException(const std::string& barracksName, int capacity)
        : std::runtime_error{ "казарма " + barracksName + " переполнена (вместимость "
                              + std::to_string(capacity) + ")" }
    {}
};

class InsufficientGoldException : public std::runtime_error
{
public:
    InsufficientGoldException(int requested, int available)
        : std::runtime_error{ "недостаточно золота: нужно " + std::to_string(requested)
                              + ", есть " + std::to_string(available) }
    {}
};// LR7 
