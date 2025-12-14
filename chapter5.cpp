#include <iostream>
#include <unordered_map>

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
struct Bank {
  Bank(Logger* logger, AccountDatabase* account_db) : logger{ logger }, account_db{account_db} {}
    void set_logger(Logger* new_logger) {
      logger = new_logger;
    }
  void make_transfer(long from, long to, double amount) {
    if (logger) logger->log_transfer(from, to, amount);
    long first_bal = account_db->get_balance(from);
    long second_bal = account_db->get_balance(to);
    account_db->set_balance(from, first_bal-amount);
    account_db->set_balance(to, second_bal+amount);
  }
private:
  Logger* logger;
  AccountDatabase* account_db;
};

int main() {
  std::cout << "Hello World!" << std::endl;

  long acc1 = 123;
  long acc2 = 777;
  ConsoleLogger logger{"We are number 1"};
  InMemoryAccountDatabase acc_db;
  Bank BOFA{&logger, &acc_db};
  BOFA.make_transfer(acc1, acc2, 10000);
  return 0;
}
