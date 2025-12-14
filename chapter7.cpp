#include <algorithm>
#include <array>
#include <iostream>

struct Empty {};
class UnsignedBigInteger {
public:
    UnsignedBigInteger() = default;
    UnsignedBigInteger(const uint8_t* data, size_t length) : length{length}{ 
        if (length > 100) {
            throw std::runtime_error("Length is too long");
        }
        std::copy(data, data + length, digits.begin());
    }
    UnsignedBigInteger operator+(const UnsignedBigInteger& other) const {
        size_t max_len{std::max(length, other.length)};
        size_t carry{};
        uint8_t result_digits[MAX_LENGTH];
        for (size_t i{}; i < max_len; i++) {
            int sum = digits[i] + other.digits[i] + carry;
            result_digits[i] = sum % 10;
            carry = sum / 10;
        }
        if (carry > 0 && max_len < 100) {
            max_len += 1;
            result_digits[max_len] = carry; 
        }
        if (carry > 0 && max_len == 100) {
            throw std::runtime_error("Overflow");
        }
        return UnsignedBigInteger{result_digits, max_len};
    }
    friend std::ostream& operator<<(std::ostream& os, const UnsignedBigInteger& ubi);
private:
    static constexpr size_t MAX_LENGTH = 100;
    std::array<uint8_t, MAX_LENGTH> digits{};
    size_t length;
};

std::ostream& operator<<(std::ostream& os, const UnsignedBigInteger& ubi) {
    for (size_t i{}; i < ubi.length; i++) {
        os << static_cast<uint8_t>(ubi.digits[i]);
    }
    return os;
}

int main() {
    std::cout << sizeof(Empty) << std::endl;
    int x = 0x1234;
    std::cout << (x | 0x1094) << std::endl;
    std::cout << (x & 0x1090) << std::endl;
    std::cout << (x ^ 0x1090) << std::endl;
    std::cout.write("write", 5);
    std::cout.width(5);
    uint8_t first_num[]{1, 0, 0};
    uint8_t second_num[]{5, 0, 0, 1};
    auto first = UnsignedBigInteger{first_num, 3};
    auto second{UnsignedBigInteger{second_num, 4}};
    std::cout << "Answer: " << (first + second) << std::endl;
}