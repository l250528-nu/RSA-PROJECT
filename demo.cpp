#include <iostream>
#include <string>
#include <cctype>
#include "rsa.h"
using namespace std;

int main()
{
    uint64 p, q, e, n, d;
    int k = 0;
    bool ok = false;
    while (!ok)
    {
        cout << "Enter p q e: ";
        cin >> p >> q >> e;
        try
        {
            generate_keys(p, q, e, n, d);
            k = block_size(n);
            ok = true;
        }
        catch (const invalid_argument& ex)
        {
            cout << "Error: " << ex.what() << endl;
        }
    }

    cout << "Public key: n = " << n << ", e = " << e << endl;
    cout << "Private key: d = " << d << endl;
    cout << "Block size: " << k << " letters" << endl;

    string message;
    cout << "Message: ";
    cin.ignore();
    getline(cin, message);
    string cleaned = "";
    for (size_t i = 0; i < message.length(); i++)
    {
        if (isalpha((unsigned char)message[i]))
            cleaned += (char)toupper((unsigned char)message[i]);
    }
    while (cleaned.length() % k != 0)
        cleaned += 'X';
    cout << "Cleaned: " << cleaned << endl;
    cout << "Plaintext blocks:";
    for (size_t i = 0; i < cleaned.length(); i += k)
    {
        uint64 M = 0;
        for (int j = 0; j < k; j++)
            M = M * 100 + (cleaned[i + j] - 'A');
        cout << " " << M;
    }
    cout << endl;

    string cipher = encrypt_text(message, n, e);
    cout << "Ciphertext: " << cipher << endl;

    string plain = decrypt_text(cipher, n, d);
    cout << "Decrypted: " << plain << endl;

    return 0;
}