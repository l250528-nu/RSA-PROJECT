#include "rsa.h"
#include <vector>
#include <cctype>

// B0: 
uint64 mul_mod(uint64 a, uint64 b, uint64 m)
{
    a = a % m;
    b = b % m;
    uint64 result = 0;
    while (b > 0)
    {
        if (b % 2 == 1)
            result = (result + a) % m;
        a = (a + a) % m;
        b = b / 2;
    }
    return result;
}

// B1: 
uint64 mod_exp(uint64 b, uint64 n, uint64 m)
{
    uint64 x = 1 % m;
    uint64 power = b % m;
    while (n > 0)
    {
        if (n % 2 == 1)
            x = mul_mod(x, power, m);
        power = mul_mod(power, power, m);
        n = n / 2;
    }
    return x;
}

// B2: 
uint64 gcd(uint64 a, uint64 b)
{
    while (b != 0)
    {
        uint64 r = a % b;
        a = b;
        b = r;
    }
    return a;
}

// B3: 
long long extended_gcd(long long a, long long b, long long& s, long long& t)
{
    std::vector<long long> quotients;
    long long r0 = a;
    long long r1 = b;
    while (r1 != 0)
    {
        quotients.push_back(r0 / r1);
        long long r = r0 % r1;
        r0 = r1;
        r1 = r;
    }
    long long g = r0;

    long long x = 1;
    long long y = 0;
    for (int i = (int)quotients.size() - 1; i >= 0; i--)
    {
        long long q = quotients[i];
        long long new_x = y;
        long long new_y = x - q * y;
        x = new_x;
        y = new_y;
    }
    s = x;
    t = y;
    return g;
}

// B4: 
uint64 mod_inverse(uint64 a, uint64 m)
{
    long long s, t;
    long long g = extended_gcd((long long)a, (long long)m, s, t);
    if (g != 1)
        throw std::invalid_argument("no inverse");
    long long r = s % (long long)m;
    if (r < 0)
        r += m;
    return (uint64)r;
}

// B5:
bool is_prime(uint64 n)
{
    if (n < 2)
        return false;
    for (uint64 d = 2; d <= n / d; d++)
    {
        if (n % d == 0)
            return false;
    }
    return true;
}

// B6:
void generate_keys(uint64 p, uint64 q, uint64 e, uint64& n, uint64& d)
{
    if (!is_prime(p) || !is_prime(q))
        throw std::invalid_argument("p and q must both be prime");
    if (p == q)
        throw std::invalid_argument("p and q must be different");

    uint64 phi = (p - 1) * (q - 1);
    if (e <= 1 || e >= phi || gcd(e, phi) != 1)
        throw std::invalid_argument("bad e: need 1 < e < (p-1)(q-1) and gcd(e, (p-1)(q-1)) = 1");

    n = p * q;
    d = mod_inverse(e, phi);
}

// B7:
uint64 encrypt(uint64 M, uint64 n, uint64 e)
{
    if (M >= n)
        throw std::invalid_argument("message block is not less than n");
    return mod_exp(M, e, n);
}

uint64 decrypt(uint64 C, uint64 n, uint64 d)
{
    if (C >= n)
        throw std::invalid_argument("cipher block is not less than n");
    return mod_exp(C, d, n);
}

// B8:
int block_size(uint64 n)
{
    uint64 z = 25;
    if (z >= n)
        throw std::invalid_argument("n is too small to hold even one letter");
    int k = 1;
    while (k < 9)
    {
        uint64 next = z * 100 + 25;
        if (next >= n)
            break;
        z = next;
        k++;
    }
    return k;
}

std::string encrypt_text(const std::string& text, uint64 n, uint64 e)
{
    int k = block_size(n);
    std::string clean = "";
    for (size_t i = 0; i < text.length(); i++)
    {
        if (isalpha((unsigned char)text[i]))
            clean += (char)toupper((unsigned char)text[i]);
    }
    while (clean.length() % k != 0)
        clean += 'X';

    size_t width = std::to_string(n).length();
    std::string result = "";

    for (size_t i = 0; i < clean.length(); i += k)
    {
        uint64 M = 0;
        for (int j = 0; j < k; j++)
            M = M * 100 + (clean[i + j] - 'A');

        uint64 C = encrypt(M, n, e);

        std::string c = std::to_string(C);
        while (c.length() < width)
            c = "0" + c;

        if (result.length() > 0)
            result += " ";
        result += c;
    }
    return result;
}

std::string decrypt_text(const std::string& blocks, uint64 n, uint64 d)
{
    int k = block_size(n);
    std::string result = "";

    uint64 num = 0;
    bool has_digits = false;

    for (size_t i = 0; i <= blocks.length(); i++)
    {
        if (i < blocks.length() && blocks[i] >= '0' && blocks[i] <= '9')
        {
            num = num * 10 + (blocks[i] - '0');
            has_digits = true;
        }
        else
        {
            if (has_digits)
            {
                uint64 M = decrypt(num, n, d);

                std::string letters(k, 'A');
                for (int j = k - 1; j >= 0; j--)
                {
                    uint64 two = M % 100;
                    if (two > 25)
                        throw std::invalid_argument("wrong key: decrypted value is not a letter");
                    letters[j] = (char)('A' + two);
                    M = M / 100;
                }
                result += letters;
            }
            num = 0;
            has_digits = false;
        }
    }
    return result;
}