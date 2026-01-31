#include <chrono>
#include <iostream>
#include <string>
#include <string_view>

class Timer
{
public:
  Timer() { reset(); }
  void reset() { m_Start = std::chrono::high_resolution_clock::now(); }
  float elapsed_s() const { return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - m_Start).count() * 0.001f * 0.001f; }
  float elapsed_ms() const { return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - m_Start).count() * 0.001f; }
private:
  std::chrono::time_point<std::chrono::high_resolution_clock> m_Start;
};

class ScopedTimer
{
public:
  ScopedTimer(std::string_view name) : m_Name(name) {}
  ~ScopedTimer()
  {
    float time = m_Timer.elapsed_ms();
    std::cout << m_Name << " - " << time << "ms\n";
  }
private:
  Timer m_Timer;
  std::string m_Name;
};

