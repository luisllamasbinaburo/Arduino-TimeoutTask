#include "TimeoutTask.h"
#include <climits>
#include <cstdlib>
#include <iostream>
unsigned long now;
unsigned long micros() { return now++; }
unsigned long millis() { return now / 1000UL; }
int successes, timeouts, evaluations;
bool ready() { return ++evaluations == 3; }
bool never() { ++evaluations; return false; }
void success() { ++successes; }
void timeout() { ++timeouts; }
#define CHECK(x) do { if (!(x)) { std::cerr << "Line " << __LINE__ << ": " #x "\n"; return EXIT_FAILURE; } } while(0)
int main() {
  TimeoutTask instance(20, ready, success, timeout); instance.Run();
  CHECK(successes == 1 && timeouts == 0 && evaluations == 3);
  evaluations = 0; TimeoutTask::Run(5, never, success, timeout);
  CHECK(successes == 1 && timeouts == 1 && evaluations == 4);
  evaluations = 0; TimeoutTask::Run(0, ready, success, timeout);
  CHECK(evaluations == 0 && timeouts == 2);
  now = ULONG_MAX - 2; TimeoutTask::Run(6, never, nullptr, timeout);
  CHECK(timeouts == 3 && now < 10);
  evaluations = 0; TimeoutTask::Run(10, ready, nullptr, nullptr);
  CHECK(evaluations == 3);
  TimeoutTask::Run(3, nullptr, nullptr, nullptr);
  std::cout << "All TimeoutTask regression checks passed\n";
}
