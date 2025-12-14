#include <ctime>
#include <iostream>
#include <stdexcept>
#include <utility>

struct Tracer {
  Tracer(const char* name) : name{ name } {
    printf("%s constructed.\n", name);
  }
  ~Tracer() {
    printf("%s destructed.\n", name);
  }
private:
  const char* const name;
};

struct TimerClass {
  TimerClass(const char* name) : name{name} {
    time(&timestamp);
  }
  ~TimerClass() {
    if (timestamp == 0) return;
    time_t curr_time;
    time(&curr_time);
    std::cout << name << ": " << difftime(curr_time, timestamp) << std::endl;
  }
  TimerClass(const TimerClass& other) : name{other.name}, timestamp{other.timestamp} {}
  TimerClass(TimerClass&& other) noexcept : name{other.name}, timestamp{other.timestamp} {
    other.timestamp = 0;
  }
  TimerClass& operator=(const TimerClass& other) {
    if (this == &other) return *this;
    name = other.name;
    timestamp = other.timestamp;
    return *this;
  }
  TimerClass& operator=(TimerClass&& other) noexcept {
    if (this == &other) return *this;
    name = other.name;
    timestamp = other.timestamp;
    other.timestamp = 0;
    return *this;
  }
  void do_nothing() {}
    
  private:
    const char* name;
    time_t timestamp;
};

struct SimpleString {
  SimpleString(size_t max_size) : max_size{max_size}, length{} {
    if (max_size == 0) {
      throw std::runtime_error("Max size must be greater than 0.");
    }
    buf = new char[max_size];
    buf[0] = 0;
  }
  ~SimpleString() {
    delete[] buf;
  }
  SimpleString(const SimpleString& other) {
    buf = new char[other.max_size];
    length = other.length;
    max_size = other.max_size;
    std::strncpy(buf, other.buf, max_size);
  }
  SimpleString(SimpleString&& other) noexcept 
    : max_size{other.max_size},
    buf{other.buf},
    length{other.length} {
    other.max_size = 0;
    other.buf = nullptr;
    other.length = 0;
  }
  SimpleString& operator=(const SimpleString& other) {
    if (this == &other) return *this;
    delete[] buf;
    buf = new char[other.max_size];
    max_size = other.max_size;
    length = other.length;
    std::strncpy(buf, other.buf, length);

    return *this;
  }
  SimpleString& operator=(SimpleString&& other) noexcept {
    if (this == &other) return *this;
    delete[] buf;
    buf = other.buf;
    max_size = other.max_size;
    length = other.length;
    other.buf = nullptr;
    other.max_size = 0;
    other.length = 0;

    return *this;
  }
  void print(const char* tag) const {
    printf("%s: %s", tag, buf);
  }
  bool append_line(const char* x) {
    const auto x_len = strlen(x);
    if (x_len + length + 2 > max_size) return false;
    std::strncpy(buf+length, x, max_size-length);
    length += x_len;
    buf[length++] = '\n';
    buf[length] = 0;
    
    return true;
  }
  private:
    size_t max_size;
    char* buf;
    size_t length;
};

long long int lots_of_math(TimerClass &&timer) {
  long long int math = 1;
  for (size_t i = 2; i < 1e10; i++) {
    math *= i;
  }
  timer.do_nothing();
  return math;
}

int main() {
  std::cout << "Hello World!" << std::endl;

  Tracer hi{"Hello"};
  TimerClass t1{"first"};
  std::cout << lots_of_math(std::move(t1)) << std::endl;

  return 0;
}
