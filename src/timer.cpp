#include "timer.hpp"

// Constructor: timer starts stopped with 0 elapsed time
Timer::Timer() {
    running = false;
    startTime = 0;
    elapsedSeconds = 0;
}

// Start the timer (records current system time)
void Timer::start() {
    running = true;
    startTime = time(nullptr);
}

// Stop the timer (adds time since start to elapsed total)
void Timer::stop() {
    if (running) {
        elapsedSeconds += static_cast<int>(time(nullptr) - startTime);
        running = false;
    }
}

// Return elapsed time in whole seconds
int Timer::elapsed() const {
    if (running) {
        return elapsedSeconds + static_cast<int>(time(nullptr) - startTime);
    }
    return elapsedSeconds;
}

// Pretty print elapsed time using hours, minutes, and seconds
void Timer::pretty_print() const {
    int total = elapsed();
    int hours   = total / 3600;
    int minutes = (total % 3600) / 60;
    int seconds = total % 60;

    if (total == 0) {
        cout << "No time has passed." << endl;
        return;
    }

    bool printed = false;

    if (hours > 0) {
        cout << hours << (hours == 1 ? " hour" : " hours");
        printed = true;
    }
    if (minutes > 0) {
        if (printed) cout << ", ";
        cout << minutes << (minutes == 1 ? " minute" : " minutes");
        printed = true;
    }
    if (seconds > 0) {
        if (printed) cout << " and ";
        cout << seconds << (seconds == 1 ? " second" : " seconds");
    }

    // "has" only when exactly one unit with a value of 1
    int nonZero = (hours > 0 ? 1 : 0) + (minutes > 0 ? 1 : 0) + (seconds > 0 ? 1 : 0);
    bool singular = (nonZero == 1) && (hours == 1 || minutes == 1 || seconds == 1);
    cout << (singular ? " has passed." : " have passed.") << endl;
}

// Return a new Timer whose elapsed time is the sum of both timers
Timer Timer::add(const Timer& other) const {
    Timer result;
    result.elapsedSeconds = this->elapsed() + other.elapsed();
    return result;
}

// Return a new Timer whose elapsed time is the difference of both timers
Timer Timer::subtract(const Timer& other) const {
    Timer result;
    int diff = this->elapsed() - other.elapsed();
    result.elapsedSeconds = (diff > 0) ? diff : 0;
    return result;
}