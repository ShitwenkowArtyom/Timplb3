#include "modAlphaCipher.h"
#include <cwctype>

inline bool isRussianLetter(wchar_t c) {
    return (c >= L'А' && c <= L'Я') || c == L'Ё' ||
           (c >= L'а' && c <= L'я') || c == L'ё';
}

inline std::wstring modAlphaCipher::getValidKey(const std::wstring& s) {
    if (s.empty()) {
        throw cipher_error("Empty key");
    }
    std::wstring tmp(s);
    for (auto& c : tmp) {
        if (!isRussianLetter(c)) {
            throw cipher_error("Invalid key: only Russian letters allowed");
        }
        if (iswlower(c)) {
            c = towupper(c);
        }
    }
    
    bool allSame = true;
    for (size_t i = 1; i < tmp.size(); i++) {
        if (tmp[i] != tmp[0]) {
            allSame = false;
            break;
        }
    }
    if (allSame && tmp.size() > 1) {
        throw cipher_error("Weak key: all characters are the same");
    }
    
    return tmp;
}

inline std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s) {
    std::wstring tmp;
    for (auto c : s) {
        if (isRussianLetter(c)) {
            if (iswlower(c)) {
                tmp.push_back(towupper(c));
            } else {
                tmp.push_back(c);
            }
        }
    }
    if (tmp.empty()) {
        throw cipher_error("Empty open text");
    }
    return tmp;
}

inline std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s) {
    if (s.empty()) {
        throw cipher_error("Empty cipher text");
    }
    for (auto c : s) {
        if (!isRussianLetter(c) || iswlower(c)) {
            throw cipher_error("Invalid cipher text: only uppercase Russian letters allowed");
        }
    }
    return s;
}

modAlphaCipher::modAlphaCipher(const std::wstring& skey) {
    for (unsigned i = 0; i < numAlpha.size(); i++) {
        alphaNum[numAlpha[i]] = i;
    }
    key = convert(getValidKey(skey));
}

std::wstring modAlphaCipher::encrypt(const std::wstring& open_text) {
    std::vector<int> work = convert(getValidOpenText(open_text));
    for (unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + key[i % key.size()]) % alphaNum.size();
    }
    return convert(work);
}

std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text) {
    std::vector<int> work = convert(getValidCipherText(cipher_text));
    for (unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + alphaNum.size() - key[i % key.size()]) % alphaNum.size();
    }
    return convert(work);
}

inline std::vector<int> modAlphaCipher::convert(const std::wstring& s) {
    std::vector<int> result;
    for (auto c : s) {
        result.push_back(alphaNum[c]);
    }
    return result;
}

inline std::wstring modAlphaCipher::convert(const std::vector<int>& v) {
    std::wstring result;
    for (auto i : v) {
        result.push_back(numAlpha[i]);
    }
    return result;
}
