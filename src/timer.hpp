#include <ctime>
#include <iostream>
using namespace std;

class Timer {
public:
    Timer();                          // Constructor: stopped state, elapsed = 0
    void start();                     // Start the timer
    void stop();                      // Stop the timer
    int elapsed() const;              // Return elapsed time in whole seconds
    void pretty_print() const;        // Print elapsed time in human-readable format
    Timer add(const Timer& other) const;       // Return new Timer with sum of elapsed times
    Timer subtract(const Timer& other) const;  // Return new Timer with difference of elapsed times

private:
    bool running;
    time_t startTime;
    int elapsedSeconds;
};
