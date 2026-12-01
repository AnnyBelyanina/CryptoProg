#include <iostream>
#include <fstream>
#include <string>
#include <cryptopp/aes.h>
#include <cryptopp/modes.h>
#include <cryptopp/filters.h>
#include <cryptopp/osrng.h>
#include <cryptopp/pwdbased.h>
#include <cryptopp/sha.h>

using namespace std;
using namespace CryptoPP;

int main() {
    int mode;
    string inFile, outFile, password;

    // Интерфейс
    cout << "Программа шифрования" << endl;
    cout << "Режим работы (1 - зашифрование, 2 - расшифрование): ";
    cin >> mode;

    cout << "Имя файла с исходными данными: ";
    cin >> inFile;
    
    cout << "Имя файла для записи результата: ";
    cin >> outFile;
    
    cout << "Пароль для формирования ключа: ";
    cin >> password;

    try {
        
        //Генерация ключа из пароля
        PKCS12_PBKDF<SHA256> pbkdf;
        byte key[AES::MAX_KEYLENGTH];
        pbkdf.DeriveKey(key, sizeof(key), 0, 
            (const byte*)password.data(), password.size(), 
            (const byte*)"my_salt", 7, 1000,0.0);

        // Генерация IV
        AutoSeededRandomPool prng;
        byte iv[AES::BLOCKSIZE];
        prng.GenerateBlock(iv, sizeof(iv));

        if (mode == 1) { // Зашифрование
            // Создание крипто-объекта
            CBC_Mode<AES>::Encryption encr;
            // Установление ключа и IV
            encr.SetKeyWithIV(key, sizeof(key), iv);
            
            // Читаем исходный файл в строку
            ifstream in(inFile, ios::binary);
            string plainText((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
            in.close();

            string cipherText;
            
            // Используем цепочки: StringSource -> StreamTransformationFilter -> StringSink
            StringSource(plainText, true,
                new StreamTransformationFilter(encr,
                    new StringSink(cipherText)));

            // Запись IV и зашифрованных данных в выходной файл
            ofstream out(outFile, ios::binary);
            out.write((char*)iv, sizeof(iv));
            out.write(cipherText.data(), cipherText.size());
            out.close();
            
            cout << "Файл успешно зашифрован!" << endl;

        } else if (mode == 2) { // Расшифрование
            
            
            // Чтение IV из начала файла (первые 16 байт)
            ifstream in(inFile, ios::binary);
            in.read((char*)iv, sizeof(iv));
            
            // Чтение оставшихся зашифрованных данных в строку
            string cipherText((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
            in.close();

            // Создание крипто-объекта для расшифрования
            CBC_Mode<AES>::Decryption decr;
            // Установка ключа и IV
            decr.SetKeyWithIV(key, sizeof(key), iv);

            string plainText;
            
            // Использование цепочки: StringSource -> StreamTransformationFilter -> StringSink
            StringSource(cipherText, true,
                new StreamTransformationFilter(decr,
                    new StringSink(plainText)));

            // Запись расшифрованных данных в выходной файл
            ofstream out(outFile, ios::binary);
            out.write(plainText.data(), plainText.size());
            out.close();
            
            cout << "Файл успешно расшифрован!" << endl;
        } else {
            cout << "Неверный режим работы!" << endl;
        }

    } catch (const Exception& e) {
        cerr << "Ошибка Crypto++: " << e.what() << endl;
        return 1;
    }

    return 0;
}
