#include "algs.h"
#include <cmath>
#include <functional>
#include <iostream>

using randProducer = std::function<ulongT()>;

class Bank {
  public:
    Bank(ulongT p, ulongT q, ulongT c) : p(p), q(q), c(c) {
        ulongT phi = (p - 1) * (q - 1);

        if (gcd(phi, c)[0] != 1) {
            throw std::invalid_argument("invalid c");
        }

        n = p * q;
        d = inverse(c, phi);

        ulongT halfLen = (std::bit_width(n) - 1) / 2;

        maxNum = ulongT{1} << halfLen;
        extra = (maxNum - 1) << halfLen;
    }

    ulongT sign(ulongT x) const {
        if (x >= n) {
            throw std::invalid_argument("sign: invalid x");
        }

        return powerDisc(x, c, n);
    }

    bool checkSign(ulongT val, ulongT y) const {
        if (val >= maxNum || y >= n) {
            return false;
        }
        return powerDisc(y, d, n) == (val | extra);
    }

    ulongT getD() const {
        return d;
    }
    ulongT getN() const {
        return n;
    }
    ulongT getExtra() const {
        return extra;
    }
    ulongT getMaxNum() const {
        return maxNum;
    }

  private:
    ulongT p;
    ulongT q;
    ulongT c;
    ulongT d;
    ulongT n;
    ulongT extra;
    ulongT maxNum;
};

class Seller {
  public:
    bool receiveOffer(ulongT value, ulongT sign, const Bank& bank) {
        return bank.checkSign(value, sign);
    }
};

class Client {
  public:
    Client(ulongT maxN, ulongT maxR, randProducer prod)
        : maxN(maxN), maxR(maxR), prod(std::move(prod)) {
        if (maxN == 0 || maxR == 0) {
            throw std::invalid_argument("invalid limits");
        }
    }

    void operate(Bank& bank, Seller& seller) {
        ulongT N = bank.getN();
        ulongT d = bank.getD();

        if (maxN >= bank.getMaxNum() || maxR >= N) {
            throw std::invalid_argument("invalid client limits");
        }

        ulongT n = 1 + prod() % maxN;
        ulongT r;
        do {
            r = 1 + prod() % maxR;
        } while (gcd(r, N)[0] != 1);

        ulongT m = n | bank.getExtra();
        ulongT x = (m * powerDisc(r, d, N)) % N;
        ulongT blindSign = bank.sign(x);
        ulongT rInv = inverse(r, N);
        ulongT sign = (blindSign * rInv) % N;
        bool accepted = seller.receiveOffer(n, sign, bank);

        std::cout << "value: " << n << '\n'
                  << "r: " << r << '\n'
                  << "message: " << m << '\n'
                  << "blinded message: " << x << '\n'
                  << "blind signature: " << blindSign << '\n'
                  << "signature: " << sign << '\n'
                  << "result: " << (accepted ? "good deal" : "bad deal")
                  << "\n\n";
    }

  private:
    ulongT maxN;
    ulongT maxR;
    randProducer prod;
};
