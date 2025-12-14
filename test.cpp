#include <algorithm>
#include <iostream>
#include <string>

struct test {
void add_year() {
  year++;
}
int get_year() {
  return year;
}
private:
  int year = 2019;
};
struct empty {};
class testing {
public:
  testing() {
    year = 2025;
  }
  int get_year() {
    return year;
  }
private:
int year;
};

enum class Operation {
  Add,
  Subtract,
  Multiply, 
  Divide
};
struct Calculator {
  Calculator(Operation o) {
    op = o;
  }
  int calculate(int a, int b) {
    if (op == Operation::Add) {
      return a + b;
    } else if (op == Operation::Subtract) {
      return a - b;
    } else if (op == Operation::Multiply) {
      return a * b;
    } else if (op == Operation::Divide) {
      return a / b;
    } else {
       throw std::runtime_error("Operation not permitted");
    }
  }

private:
Operation op;
};

int main() {
  auto i{ 0x01B99644 };
  std::string x{ "DFaeeillnor" };
  while (i--) std::next_permutation(x.begin(), x.end());
  std::cout << x;
  test clock;
  std::cout << clock.get_year() << std::endl;
  std::cout << sizeof(test) << std::endl;
  std::cout << sizeof(empty) << std::endl;
  testing clock_class{};
  std::cout << clock_class.get_year() << std::endl;
  std::cout << sizeof(clock_class) << std::endl;
  Calculator calc{Operation::Divide};
  int val = calc.calculate(10, 5);
  std::cout << "Calc Value: " << val << std::endl;
  return 0;
}
