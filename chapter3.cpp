#include <cstdio>
#include <ostream>
#include <iostream>

char read_from(char* arr, size_t size, bool read_upper = true) {
  return (read_upper) ? arr[size] : arr[0];
}

void write_to(char* arr, size_t size, char l, bool write_upper = true) {
  (write_upper) ? arr[size] = l : arr[0] = l;
}
  
struct Element {
  Element* previous{};
  Element* next{};
  void insert_after(Element* new_element) {
    new_element->next = next;
    next = new_element;
  }
  char prefix[2];
  short operating_number;
};

struct Stormtrooper {
  Stormtrooper* previous{};
  Stormtrooper* next{};
  void insert_after(Stormtrooper* new_element) {
    new_element->next = next;
    new_element->previous = this;
    if (next) {
      next->previous = new_element;
    }
    next = new_element;
  }
  void insert_before(Stormtrooper* new_element) {
    new_element->next = this;
    new_element->previous = previous;
    if (previous) {
      previous->next = new_element;
    }

    previous = new_element;
  }
  char prefix[2];
  short operating_number;
};

std::ostream& operator<<(std::ostream& os, const Stormtrooper& s) {
  os << "stormstrooper "
     << s.prefix[0]
     << s.prefix[1]
     << "-"
     << s.operating_number;
  return os;
}

int main() {
  char lower[] = "abc?e";
  char upper[] = "ABC?E";
  char* upper_ptr = upper;

  lower[3] = 'd';
  upper_ptr[3] = 'D';

  printf("lower: %s\nupper: %s\n", lower, upper);

  int len = sizeof(lower) / sizeof(lower[0]) - 2;
  write_to(lower, len, 'e', false);
  write_to(lower, len, 'a');

  std::cout << lower << "\n" << read_from(lower, len, true) << read_from(lower, len, false) << std::endl;

  Stormtrooper one, two, three;
  one.prefix[0] = 'T';
  one.prefix[1] = 'K';
  one.operating_number = 421;
  one.insert_after(&three);
  two.prefix[0] = 'F';
  two.prefix[1] = 'N';
  two.operating_number = 2187;
  three.insert_before(&two);
  three.prefix[0] = 'L';
  three.prefix[1] = 'S';
  three.operating_number = 005;

  for (Stormtrooper *cursor = &one; cursor; cursor = cursor->next) {
    printf("stormtrooper %c%c-%d\n",
        cursor->prefix[0],
        cursor->prefix[1],
        cursor->operating_number
        );
  }
  printf("\n");

  for (auto *cursor = &three; cursor; cursor = cursor->previous) {
    printf("stormtrooper %c%c-%d\n",
        cursor->prefix[0],
        cursor->prefix[1],
        cursor->operating_number
        );
  }

  return 0;
}
