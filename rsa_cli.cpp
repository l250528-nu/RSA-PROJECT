#include <iostream>
#include <string>
#include "rsa.h"
using namespace std;

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        cout << "ERR no command" << endl;
        return 1;
    }
    string cmd = argv[1];
    string result = "";  

    try
    {
        if (cmd == "keys" && argc == 5)          
        {
            uint64 n, d;
            generate_keys(stoull(argv[2]), stoull(argv[3]), stoull(argv[4]), n, d);
            result = to_string(n) + " " + to_string(d) + " " + to_string(block_size(n));
        }
        else if (cmd == "enc" && argc == 5)      
        {
            result = encrypt_text(argv[4], stoull(argv[2]), stoull(argv[3]));
        }
        else if (cmd == "dec" && argc == 5)      
        {
            result = decrypt_text(argv[4], stoull(argv[2]), stoull(argv[3]));
        }
        else if (cmd == "pow" && argc == 5)      
        {
            result = to_string(mod_exp(stoull(argv[2]), stoull(argv[3]), stoull(argv[4])));
        }
        else if (cmd == "egcd" && argc == 4)     
        {
            long long s, t;
            long long g = extended_gcd(stoll(argv[2]), stoll(argv[3]), s, t);
            result = to_string(g) + " " + to_string(s) + " " + to_string(t);
        }
        else if (cmd == "mulmod" && argc == 5)   
        {
            result = to_string(mul_mod(stoull(argv[2]), stoull(argv[3]), stoull(argv[4])));
        }
        else if (cmd == "gcd" && argc == 4)      
        {
            result = to_string(gcd(stoull(argv[2]), stoull(argv[3])));
        }
        else if (cmd == "inv" && argc == 4)      
        {
            result = to_string(mod_inverse(stoull(argv[2]), stoull(argv[3])));
        }
        else if (cmd == "prime" && argc == 3)    
        {
            result = is_prime(stoull(argv[2])) ? "1" : "0";
        }
        else if (cmd == "encn" && argc == 5)     
        {
            result = to_string(encrypt(stoull(argv[2]), stoull(argv[3]), stoull(argv[4])));
        }
        else if (cmd == "decn" && argc == 5)     // decn C n d
        {
            result = to_string(decrypt(stoull(argv[2]), stoull(argv[3]), stoull(argv[4])));
        }
        else if (cmd == "bs" && argc == 3)       
        {
            result = to_string(block_size(stoull(argv[2])));
        }
        else if (cmd == "brk" && argc == 5)      
        {
            uint64 n = stoull(argv[2]);
            uint64 e = stoull(argv[3]);
            uint64 p = 2;
            while (p <= n / p && n % p != 0)
                p++;
            if (n % p != 0)
                throw invalid_argument("n is prime, so there is nothing to factor");
            uint64 q = n / p;
            uint64 phi = (p - 1) * (q - 1);
            uint64 d = mod_inverse(e, phi);
            result = to_string(p) + " " + to_string(q) + " " + to_string(d) + " " + decrypt_text(argv[4], n, d);
        }
        else
        {
            cout << "ERR bad command" << endl;
            return 0;
        }
        cout << "OK " << result << endl;
    }
    catch (const invalid_argument& ex)
    {
        cout << "ERR " << ex.what() << endl;
    }
    catch (const out_of_range&)
    {
        cout << "ERR number is too big" << endl;
    }
    return 0;
}