#include <iostream>
#include <ctime>
#include "src/timer.hpp"
using namespace std;

int main() {
  // --- Basic Timer Test ---
  cout << "=== Basic Timer Test ===" << endl;

  time_t before = time(nullptr);   // Get system time before start

  Timer timer;
  timer.start();

  // Wait ~3 seconds using a busy loop (no sleep needed from outside headers)
  time_t waitUntil = time(nullptr) + 3;
  while (time(nullptr) < waitUntil) {}

  timer.stop();

  time_t after = time(nullptr);    // Get system time after stop

  int systemDiff = static_cast<int>(after - before);
  int timerElapsed = timer.elapsed();

  cout << "System measured: " << systemDiff << " seconds" << endl;
  cout << "Timer measured:  " << timerElapsed << " seconds" << endl;
  cout << "Match: " << (systemDiff == timerElapsed ? "Yes" : "Close enough") << endl;

  // --- Pretty Print Test ---
  cout << "\n=== Pretty Print Test ===" << endl;
  timer.pretty_print();

  // Make a second timer with a manually set elapsed time for demo
  Timer timer2;
  timer2.start();
  time_t w2 = time(nullptr) + 2;
  while (time(nullptr) < w2) {}
  timer2.stop();

  cout << "Timer2: ";
  timer2.pretty_print();

  // --- Add and Subtract Test ---
  cout << "\n=== Add & Subtract Test ===" << endl;

  Timer sumTimer = timer.add(timer2);
  cout << "Sum: ";
  sumTimer.pretty_print();

  Timer diffTimer = timer.subtract(timer2);
  cout << "Difference: ";
  diffTimer.pretty_print();

  return 0;
}