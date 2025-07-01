// taskManager.hpp
// Author: [Tomas Deingruber]
// Date: [June 2025]
#pragma once

#include <functional>
#include <chrono>
#include <thread>
#include <vector>

#include "dllCommon.hpp"

// Time alias
using Clock = std::chrono::steady_clock;
using Duration = std::chrono::milliseconds;

class App; // Forward declaration for TaskManager

class TimedTask
{
public:
    TimedTask(const std::string &name, double intervalMs, std::function<void()> task)
        : name(name), interval(intervalMs), callback(std::move(task)), accumulator(0.0), enabled(true) {}

    void update(double deltaMs)
    {
        if (!enabled)
            return;

        accumulator += deltaMs;
        if (accumulator >= interval)
        {
            callback(); // Run the task
            accumulator = 0.0;
        }
    }

    std::string getName() const { return name; }

    void enable() { enabled = true; }
    void disable() { enabled = false; }
    bool isEnabled() const { return enabled; }

private:
    std::string name;               // Name of the task for identification
    double interval;                // How often to run (in ms)
    std::function<void()> callback; // What to run
    double accumulator;             // Accumulated delta time
    bool enabled;                   // Enabled/disabled flag
};

class TaskManager : private std::vector<TimedTask>
{
public:
    TaskManager() = default;
    ~TaskManager() = default;

    // TODO: Not the best, only hides the emplace from std::vector
    template <class... T>
    _CONSTEXPR20 decltype(auto) emplace_back(T &&...val)
    {
        // C++26 pack indexing
        // auto tmp = val...[0];
        // std::cout << "Adding Task '" << tmp << "'" << std::endl;

        auto tup = std::forward_as_tuple(std::forward<T>(val)...);
        std::cout << "Adding Task '" << std::get<0>(tup) << "'" << std::endl;

        return std::vector<TimedTask>::emplace_back(std::forward<T>(val)...);
    }

    void disableTask(std::string name)
    {
        for (auto &task : *this)
        {
            if (task.isEnabled() && task.getName() == name)
            {
                task.disable();
                break;
            }
        }
    }

    void enableTask(std::string name)
    {
        for (auto &task : *this)
        {
            if (!task.isEnabled() && task.getName() == name)
            {
                task.enable();
                break;
            }
        }
    }

    void toggleTask(std::string name)
    {
        for (auto &task : *this)
        {
            if (task.getName() == name)
            {
                if (task.isEnabled())
                {
                    task.disable();
                }
                else
                {
                    task.enable();
                }
                return;
            }
        }

        std::cerr << "\033[31mTask '" << name << "' not found!\033[0m" << std::endl;
    }

    bool getTaskEnabled(std::string name) const
    {
        for (const auto &task : *this)
        {
            if (task.getName() == name)
            {
                return task.isEnabled();
            }
        }

        std::cerr << "\033[31mTask '" << name << "' not found!\033[0m" << std::endl;
        return false; // Task not found, return false
    }

    void scheduleExit()
    {
        schedule_exit = true; // Set the exit flag to true
    }

private:
    // Update all tasks with the given delta time
    int updateAll(double deltaMs)
    {
        if (schedule_exit)
        {
            return 1; // If exit is scheduled, do not update tasks
        }

        for (auto &task : *this)
        {
            task.update(deltaMs);
        }

        return 0; // Indicate that tasks were updated successfully
    }

    bool schedule_exit = false; // Flag to indicate if the application should exit

    friend class App; // Allow App to access private members
};
