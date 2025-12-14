#include <concepts>
#include <iostream>
#include <vector>
#include <unordered_map>

template<typename X, typename Y, typename Z>
struct TemplateClass {
  X foo(Y&);
private:
  Z* member;
};

template <typename T>
void print_value(T value) {
  std::cout << value << std::endl;
}
template <typename T>
concept Numeric = std::is_arithmetic_v<T>;

template <Numeric T>
T add_numeric_values(T a, T b) {
  return a + b;
}

template <typename T>
concept CustomAddable = requires(T a, T b) {
  { a + b } -> std::convertible_to<T>;
};

template<typename T>
concept Averagable =
  std::is_default_constructible_v<T> &&
  requires (T a, T b) {
    { a += b } -> std::convertible_to<T>;
    { a / size_t{ 1 } } -> std::convertible_to<T>;
  };

template<Averagable A>
A mean(A* values, size_t length) {
  A result{};
  for (size_t i{}; i < length; i++) {
    result += values[i];
  }
  return result / length;
}
struct new_num {
  new_num() = default;
  new_num(int val1, int val2) : i{val1}, j{val2} {}
  new_num operator+=(const new_num& other) {
    this->i += other.i;
    this->j += other.j;
    return *this;
  }
  new_num operator/(size_t divisor) {
    return new_num(this->i / static_cast<int>(divisor), this->j / static_cast<int>(divisor));
  }
  friend std::ostream& operator<<(std::ostream& os, const new_num& nn) {
    return os << nn.i << " " << nn.j;
  }
private:
    int i=0, j=0;
};

template<typename T>
requires std::copy_constructible<T> && std::is_arithmetic_v<T>
T get_copy(T* pointer) {
  if (!pointer) throw std::runtime_error{"Null-pointer dereference"};
  return *pointer;
}

int mode(const int* values, size_t length) {
  if (length == 0 || values == nullptr) throw std::runtime_error{"Array is empty or null"};
  std::unordered_map<int, int> ans{};
  for (size_t i = 0; i < length; i++) {
    ans[values[i]]++;
  }
  int max_count{};
  std::vector<int> mode{};
  for (const auto& [value, count] : ans) {
    if (count > max_count) {
      max_count = count;
      mode.clear();
      mode.push_back(value);
    } else if (count == max_count) {
      mode.push_back(value);
    }
  }
  return mode.size() > 1 ? 0 : mode[0];
}
template<typename T>
requires std::is_integral_v<T>
T mode(T* values, size_t length) {
  if (length == 0 || values == nullptr) throw std::runtime_error{"Array is empty or null"};
  std::unordered_map<T, int> ans{};
  for (size_t i{}; i < length; i++) {
    ans[values[i]]++;
  }
  int max_count{};
  std::vector<T> mode{};
  for (const auto& [value, count] : ans) {
    if (count > max_count) {
      max_count = count;
      mode.clear();
      mode.push_back(value);
    } else if (count == max_count) {
      mode.push_back(value);
    }
  }
  return mode.size() > 1 ? 0 : mode[0];
}
template <typename T, size_t Length>
T mean(const T (&values)[Length]) {
  if (Length == 0 || values == nullptr) throw std::runtime_error{"Array is empty or null"};
  T result{};
  for (size_t i = 0; i < Length; i++) {
    result += values[i];
  }
  return result / Length;
}
struct Logger {
  virtual ~Logger() = default;
  virtual void log_transfer(long from, long to, double amount) = 0;
};
struct ConsoleLogger : Logger {
  ConsoleLogger(const char* pre_str) : pre_str{ pre_str } {} 
  void log_transfer(long from, long to, double amount) override {
    printf("%s [cons] %ld -> %ld: %f\n", pre_str, from, to, amount);
  }
  const char *pre_str;
};
struct AccountDatabase {
  virtual ~AccountDatabase() = default;
  virtual double get_balance(long id) = 0;
  virtual void set_balance(long id, double amount) = 0;
};
struct InMemoryAccountDatabase : AccountDatabase {
  double get_balance(long id) override {
    return account_nums[id];
  }
  void set_balance(long id, double amount) override {
    account_nums[id] = amount;
  }
  std::unordered_map<long, double> account_nums{};
};
struct Account {
  virtual ~Account() = default;
  virtual long get_id() const = 0;
  virtual double get_balance() const = 0;
  virtual void set_balance(double amount) = 0;
};

struct CheckingAccount : Account {
  CheckingAccount(long id, double balance = 0.0) : id{id}, balance{balance} {}
  long get_id() const override { return id; }
  double get_balance() const override { return balance; }
  void set_balance(double amount) override { balance = amount; }
private:
  long id;
  double balance;
};

struct SavingsAccount : Account {
  SavingsAccount(long id, double balance = 0.0) : id{id}, balance{balance} {}
  long get_id() const override { return id; }
  double get_balance() const override { return balance; }
  void set_balance(double amount) override { balance = amount; }
private:
  long id;
  double balance;
};

template<typename T>
struct Bank {
  Bank(Logger* logger, AccountDatabase* account_db) : logger{ logger }, account_db{account_db} {}
    void set_logger(Logger* new_logger) {
      logger = new_logger;
    }
  template<typename AccountType>
  AccountType* create_account(long id, double initial_balance = 0.0) {
    return new AccountType{id, initial_balance};
  }
  void make_transfer(T* from, T* to, double amount) {
    if (logger) logger->log_transfer(from->get_id(), to->get_id(), amount);
    double first_bal = from->get_balance();
    double second_bal = to->get_balance();
    from->set_balance(first_bal - amount);
    to->set_balance(second_bal + amount);
  }
private:
  Logger* logger;
  AccountDatabase* account_db;
};

int main() {
  std::cout << "Hello World!" << std::endl;
  double d_nums[]{155.51231223, 120.123111, 130};
  int i_nums[]{123123, 5, 0, 5};
  std::cout << mean(d_nums, 3) << "\n" << mean(i_nums, 3) << std::endl;
  std::string t{"Hello"};
  //mean(t, 6);
  new_num t1[]{new_num{123, 5}, new_num{1225123, -123}, new_num{-1444, 0}};
  std::cout << "struct mean: " << mean(t1, 3) << std::endl;
  std::cout << "test: " << mean(t1, 0) << std::endl;

  get_copy(d_nums);
  std::cout << "mode: " << mode(i_nums, 4) << std::endl;
  // Fails to compile because double is not integral
  // std::cout << "mode: " << mode<double>(d_nums, 3) << std::endl;
  std::cout << "mean: " << mean(d_nums) << " " << mean(i_nums) << std::endl;

  // Bank demonstration with Account interface
  std::cout << "\n=== Bank Account Demonstration ===" << std::endl;
  ConsoleLogger logger("TRANSFER");
  InMemoryAccountDatabase db;
  Bank<Account> bank(&logger, &db);

  // Create several checking and savings accounts
  CheckingAccount* checking1 = bank.create_account<CheckingAccount>(1001, 1000.0);
  CheckingAccount* checking2 = bank.create_account<CheckingAccount>(1002, 500.0);
  SavingsAccount* savings1 = bank.create_account<SavingsAccount>(2001, 2000.0);
  SavingsAccount* savings2 = bank.create_account<SavingsAccount>(2002, 1500.0);
  SavingsAccount* savings3 = bank.create_account<SavingsAccount>(2003, 3000.0);

  std::cout << "\nInitial balances:" << std::endl;
  std::cout << "Checking Account " << checking1->get_id() << ": $" << checking1->get_balance() << std::endl;
  std::cout << "Checking Account " << checking2->get_id() << ": $" << checking2->get_balance() << std::endl;
  std::cout << "Savings Account " << savings1->get_id() << ": $" << savings1->get_balance() << std::endl;
  std::cout << "Savings Account " << savings2->get_id() << ": $" << savings2->get_balance() << std::endl;
  std::cout << "Savings Account " << savings3->get_id() << ": $" << savings3->get_balance() << std::endl;

  // Make several transactions
  std::cout << "\nMaking transactions..." << std::endl;
  bank.make_transfer(checking1, savings1, 200.0);
  bank.make_transfer(savings2, checking2, 300.0);
  bank.make_transfer(savings1, savings3, 500.0);
  bank.make_transfer(checking2, checking1, 100.0);
  bank.make_transfer(savings3, checking1, 250.0);

  std::cout << "\nFinal balances:" << std::endl;
  std::cout << "Checking Account " << checking1->get_id() << ": $" << checking1->get_balance() << std::endl;
  std::cout << "Checking Account " << checking2->get_id() << ": $" << checking2->get_balance() << std::endl;
  std::cout << "Savings Account " << savings1->get_id() << ": $" << savings1->get_balance() << std::endl;
  std::cout << "Savings Account " << savings2->get_id() << ": $" << savings2->get_balance() << std::endl;
  std::cout << "Savings Account " << savings3->get_id() << ": $" << savings3->get_balance() << std::endl;

  // Clean up
  delete checking1;
  delete checking2;
  delete savings1;
  delete savings2;
  delete savings3;

  return 0;
}
