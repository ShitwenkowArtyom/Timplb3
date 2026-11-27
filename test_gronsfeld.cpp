#include <clocale>
#include <string>
#include <ostream>
#include <locale>
#include <codecvt>

std::ostream& operator<<(std::ostream& os, const std::wstring& ws)
{
    std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
    return os << conv.to_bytes(ws);
}

#include <UnitTest++/UnitTest++.h>
#include "modAlphaCipher.h"

using namespace std;

struct KeyB_fixture {
    modAlphaCipher* p;
    KeyB_fixture() {
        p = new modAlphaCipher(L"Б");
    }
    ~KeyB_fixture() {
        delete p;
    }
};

SUITE(KeyTest)
{
    TEST(ValidKey) {
        CHECK_EQUAL(wstring(L"БВГБВ"), modAlphaCipher(L"БВГ").encrypt(L"ААААА"));
    }
    TEST(LongKey) {
        CHECK_EQUAL(wstring(L"БВГДЕ"), modAlphaCipher(L"БВГДЕЁЖЗИЙ").encrypt(L"ААААА"));
    }
    TEST(LowCaseKey) {
        CHECK_EQUAL(wstring(L"БВГБВ"), modAlphaCipher(L"бвг").encrypt(L"ААААА"));
    }
    TEST(DigitsInKey) {
        CHECK_THROW(modAlphaCipher cp(L"Б1"), cipher_error);
    }
    TEST(PunctuationInKey) {
        CHECK_THROW(modAlphaCipher cp(L"Б,В"), cipher_error);
    }
    TEST(WhitespaceInKey) {
        CHECK_THROW(modAlphaCipher cp(L"Б  В"), cipher_error);
    }
    TEST(EmptyKey) {
        CHECK_THROW(modAlphaCipher cp(L""), cipher_error);
    }
    TEST(WeakKey) {
        CHECK_THROW(modAlphaCipher cp(L"ААА"), cipher_error);
    }
}

SUITE(EncryptTest)
{
    TEST_FIXTURE(KeyB_fixture, UpCaseString) {
        CHECK_EQUAL(wstring(L"ТЫЁЩЭЗЁЁЪЖЮУЙЦНАДЛЙЦХСБОЧФИТЛЙЦВФМПЛЕБГЬРЁКШБЯ"),
                    p->encrypt(L"СЪЕШЬЖЕЕЩЁЭТИХМЯГКИХФРАНЦУЗСКИХБУЛОКДАВЫПЕЙЧАЮ"));
    }
    TEST_FIXTURE(KeyB_fixture, LowCaseString) {
        CHECK_EQUAL(wstring(L"ТЫЁЩЭЗЁЁЪЖЮУЙЦНАДЛЙЦХСБОЧФИТЛЙЦВФМПЛЕБГЬРЁКШБЯ"),
                    p->encrypt(L"съешьжеещёэтихмягкихфранцузскихбулокдавыпейчаю"));
    }
    TEST_FIXTURE(KeyB_fixture, StringWithWhitespaceAndPunct) {
        CHECK_EQUAL(wstring(L"ТЫЁЩЭЗЁЁЪЖЮУЙЦНАДЛЙЦХСБОЧФИТЛЙЦВФМПЛЕБГЬРЁКШБЯ"),
                    p->encrypt(L"Съешь же ещё этих мягких французских булок, да выпей чаю!!!"));
    }
    TEST_FIXTURE(KeyB_fixture, StringWithNumbers) {
        CHECK_EQUAL(wstring(L"ТОПГЬНДПЕПН"), p->encrypt(L"С Новым 2026 Годом"));
    }
    TEST_FIXTURE(KeyB_fixture, EmptyString) {
        CHECK_THROW(p->encrypt(L""), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, NoAlphaString) {
        CHECK_THROW(p->encrypt(L"1234+8765=9999"), cipher_error);
    }
    TEST(MaxShiftKey) {
        CHECK_EQUAL(wstring(L"РЩДЧЫЁДДШЕЬСЗФЛЮВЙЗФУПЯМХТЖРЙЗФАТКНЙГЯБЪОДИЦЯЭ"),
                    modAlphaCipher(L"Я").encrypt(L"СЪЕШЬЖЕЕЩЁЭТИХМЯГКИХФРАНЦУЗСКИХБУЛОКДАВЫПЕЙЧАЮ"));
    }
}

SUITE(DecryptTest)
{
    TEST_FIXTURE(KeyB_fixture, UpCaseString) {
        CHECK_EQUAL(wstring(L"СЪЕШЬЖЕЕЩЁЭТИХМЯГКИХФРАНЦУЗСКИХБУЛОКДАВЫПЕЙЧАЮ"),
                    p->decrypt(L"ТЫЁЩЭЗЁЁЪЖЮУЙЦНАДЛЙЦХСБОЧФИТЛЙЦВФМПЛЕБГЬРЁКШБЯ"));
    }
    TEST_FIXTURE(KeyB_fixture, LowCaseString) {
        CHECK_THROW(p->decrypt(L"тЫЁЩЭЗЁЁЪЖЮУЙЦНАДЛЙЦХСБОЧФИТЛЙЦВФМПЛЕБГЬРЁКШБЯ"), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, WhitespaceString) {
        CHECK_THROW(p->decrypt(L"ТЫЁЩ ЭЗЁЁ ЪЖЮУ ЙЦНА ДЛЙЦ ХСБО ЧФИТ ЛЙЦВ ФМПЛ ЕБГЬ РЁКШ БЯ"), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, DigitsString) {
        CHECK_THROW(p->decrypt(L"ТОПГЬН2026ДПЕПН"), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, PunctString) {
        CHECK_THROW(p->decrypt(L"РСЙГЁУ,НЙС"), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, EmptyString) {
        CHECK_THROW(p->decrypt(L""), cipher_error);
    }
    TEST(MaxShiftKey) {
        CHECK_EQUAL(wstring(L"СЪЕШЬЖЕЕЩЁЭТИХМЯГКИХФРАНЦУЗСКИХБУЛОКДАВЫПЕЙЧАЮ"),
                    modAlphaCipher(L"Я").decrypt(L"РЩДЧЫЁДДШЕЬСЗФЛЮВЙЗФУПЯМХТЖРЙЗФАТКНЙГЯБЪОДИЦЯЭ"));
    }
}

int main()
{
     if (!setlocale(LC_ALL, "ru_RU.UTF-8"))
        setlocale(LC_ALL, "C.UTF-8");
    return UnitTest::RunAllTests();
}
