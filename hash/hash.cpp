// Заголовки стандартной библиотеки Си++
#include <iostream>
#include <fstream>
#include <string>

// Заголовки библиотеки Crypto++
#include <cryptopp/sha.h>       // SHA-256
#include <cryptopp/hex.h>       // HexEncoder
#include <cryptopp/filters.h>   // HashFilter
#include <cryptopp/files.h>     // FileSource, FileSink

int main(int argc, char* argv[]){
    
    using namespace CryptoPP;
    
    // Проверяем, передали ли имя файла 
    if (argc != 2) {
        std::cout << "Usage: " << argv[0] << " <name file>" << std::endl;
        return 1;
    }
    
   std::string filename = argv[1];
    
    // Проверяем, существует ли файл
    std::ifstream test(filename);
    if (!test){
        std::cout << "File wasn't found" << std::endl;
        return 1;
    }
    test.close();
    
    // Создаем объект-"хэширователь" для SHA256
    SHA256 hash;
    
    // Выводим параметры алгоритма
    std::cout << "Name: " << hash.AlgorithmName() << std::endl;
    std::cout << "Digest size: " << hash.DigestSize() << std::endl;
    std::cout << "Block size: " << hash.BlockSize() << std::endl;
    
    // куда запишем результат
    std::string digest;
    
    // создаем цепочку преобразования
    FileSource(filename.c_str(), true,             // источник-стока
                 new HashFilter(hash,       // фильтр-"хеширователь"
                                new HexEncoder(     // кодировщик в строку цифр
                                //new Base64Encoder(   // альтернатива - кодировщик в base64
                                    new StringSink(digest))));  // строка-приемник
    // выводим сообщение и его хэш
    std::cout << "File: " << filename << std::endl;
    std::cout << "Digest : " << digest << std::endl;
    return 0;
    
}
