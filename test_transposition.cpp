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
#include "transpositionCipher.h"

using namespace std;

struct Key4_fixture {
    TranspositionCipher* p;
    Key4_fixture() {
        p = new TranspositionCipher(4);
    }
    ~Key4_fixture() {
        delete p;
    }
};

SUITE(KeyTest)
{
    TEST(ValidKey) {
        CHECK_EQUAL(wstring(L"ГЗВЖБЕАД"), TranspositionCipher(4).encrypt(L"АБВГДЕЖЗ"));
    }
    TEST(TrivialKey) {
        CHECK_THROW(TranspositionCipher cp(1), cipher_error);
    }
    TEST(ZeroKey) {
        CHECK_THROW(TranspositionCipher cp(0), cipher_error);
    }
    TEST(NegativeKey) {
        CHECK_THROW(TranspositionCipher cp(-3), cipher_error);
    }
    TEST(TooLargeKey) {
        CHECK_THROW(TranspositionCipher cp(10001), cipher_error);
    }
}

SUITE(EncryptTest)
{
    TEST_FIXTURE(Key4_fixture, FullTable) {
        CHECK_EQUAL(wstring(L"ГЗВЖБЕАД"), p->encrypt(L"АБВГДЕЖЗ"));
    }
    TEST_FIXTURE(Key4_fixture, IncompleteLastRow) {
        CHECK_EQUAL(wstring(L"ГВЖБЕАД"), p->encrypt(L"АБВГДЕЖ"));
    }
    TEST_FIXTURE(Key4_fixture, LowCaseString) {
        CHECK_EQUAL(wstring(L"гзвжбеад"), p->encrypt(L"абвгдежз"));
    }
    TEST_FIXTURE(Key4_fixture, StringWithWhitespaceAndPunct) {
        CHECK_EQUAL(wstring(L"В !И,РРТИПЕМ"), p->encrypt(L"ПРИВЕТ, МИР!"));
    }
    TEST_FIXTURE(Key4_fixture, EmptyString) {
        CHECK_THROW(p->encrypt(L""), cipher_error);
    }
    TEST_FIXTURE(Key4_fixture, TextShorterThanKey) {
        CHECK_THROW(p->encrypt(L"АБВ"), cipher_error);
    }
    TEST_FIXTURE(Key4_fixture, TextLengthEqualsKey) {
        CHECK_THROW(p->encrypt(L"АБВГ"), cipher_error);
    }
    TEST_FIXTURE(Key4_fixture, NonPrintableChar) {
        CHECK_THROW(p->encrypt(L"АБВГДЕЖ\tЗ"), cipher_error);
    }
    TEST(OtherKey) {
        CHECK_EQUAL(wstring(L"ДКГИВЗБЖАЕ"), TranspositionCipher(5).encrypt(L"АБВГДЕЖЗИК"));
    }
}

SUITE(DecryptTest)
{
    TEST_FIXTURE(Key4_fixture, FullTable) {
        CHECK_EQUAL(wstring(L"АБВГДЕЖЗ"), p->decrypt(L"ГЗВЖБЕАД"));
    }
    TEST_FIXTURE(Key4_fixture, IncompleteLastRow) {
        CHECK_EQUAL(wstring(L"АБВГДЕЖ"), p->decrypt(L"ГВЖБЕАД"));
    }
    TEST_FIXTURE(Key4_fixture, LowCaseString) {
        CHECK_EQUAL(wstring(L"абвгдежз"), p->decrypt(L"гзвжбеад"));
    }
    TEST_FIXTURE(Key4_fixture, StringWithWhitespaceAndPunct) {
        CHECK_EQUAL(wstring(L"ПРИВЕТ, МИР!"), p->decrypt(L"В !И,РРТИПЕМ"));
    }
    TEST_FIXTURE(Key4_fixture, EmptyString) {
        CHECK_THROW(p->decrypt(L""), cipher_error);
    }
    TEST_FIXTURE(Key4_fixture, TextShorterThanKey) {
        CHECK_THROW(p->decrypt(L"АБВ"), cipher_error);
    }
    TEST_FIXTURE(Key4_fixture, NonPrintableChar) {
        CHECK_THROW(p->decrypt(L"ГЗВЖ\tБЕАД"), cipher_error);
    }
    TEST(RoundTrip) {
        TranspositionCipher cp(5);
        wstring text = L"СЪЕШЬ ЖЕ ЕЩЁ ЭТИХ МЯГКИХ ФРАНЦУЗСКИХ БУЛОК, ДА ВЫПЕЙ ЧАЮ";
        CHECK_EQUAL(text, cp.decrypt(cp.encrypt(text)));
    }
}

int main()
{
    if (!setlocale(LC_ALL, "ru_RU.UTF-8"))
        setlocale(LC_ALL, "C.UTF-8");
    return UnitTest::RunAllTests();
}
