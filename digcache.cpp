#include "digcache.h"
#include <random>

int main() {
    constexpr ulongT p = 401;
    constexpr ulongT q = 409;
    constexpr ulongT c = 7;

    constexpr ulongT maxN = 255;
    constexpr ulongT maxR = 100;

    randProducer prod =
        [gen = std::mt19937_64{std::random_device{}()}]() mutable -> ulongT {
        return static_cast<ulongT>(gen());
    };

    Bank bank(p, q, c);
    Seller seller;
    Client client(maxN, maxR, prod);

    for (int i = 0; i < 10; ++i) {
        client.operate(bank, seller);
    }

    return 0;
}
