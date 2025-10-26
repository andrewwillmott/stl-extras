#include "vector_set.hpp"
#include "vector_map.hpp"

#include "fixed_string.hpp"
#include "fixed_vector.hpp"

#include <string>

void TestVector()
{
    typedef std::vector_map<std::string, int> NameToInt;
    NameToInt map;

    map["bob"] = 88;
    map["mary"] = 99;
    map["cake"] = 11;

    auto it_and_add = map.insert({"wibble", 20});

    for (const NameToInt::KeyValue& key_value : map)
        printf("%s -> %d\n", key_value.first.c_str(), key_value.second);

    map.erase("wibble");

    printf("----\n");

    for (const NameToInt::KeyValue& key_value : map)
        printf("%s -> %d\n", key_value.first.c_str(), key_value.second);

    ////////////////////////////////////////////////////////////////////////////

    typedef std::vector_set<std::string> Names;
    Names names;

    names.insert("bob" );
    names.insert("mary");
    names.insert("cake");

    auto it = names.insert("wibble");

    printf("----\n");
    for (const std::string& key : names)
        printf("%s\n", key.c_str());

    names.erase("wibble");

    printf("----\n");
    for (const std::string& key : names)
        printf("%s\n", key.c_str());

   printf("\n");
}

void TestFixed()
{
    typedef std::fixed_vector_map<std::fixed_string_32, int, 64> NameToInt;
    NameToInt map;

    map["bob"] = 88;
    map["mary"] = 99;
    map["cake"] = 11;

    auto it_and_add = map.insert({"wibble", 20});

    for (const NameToInt::KeyValue& key_value : map)
        printf("%s -> %d\n", key_value.first.c_str(), key_value.second);

    map.erase("wibble");

    printf("----\n");

    for (const NameToInt::KeyValue& key_value : map)
        printf("%s -> %d\n", key_value.first.c_str(), key_value.second);

    ////////////////////////////////////////////////////////////////////////////

    typedef std::fixed_vector_set<std::fixed_string<100>, 64> Names;
    Names names;

    names.insert("bob" );
    names.insert("mary");
    names.insert("cake");

    auto it = names.insert("wibble");

    printf("----\n");
    for (const auto& key : names)
        printf("%s\n", key.c_str());

    names.erase("wibble");

    printf("----\n");
    for (const auto& key : names)
        printf("%s\n", key.c_str());

   printf("\n");
}

int main()
{
    TestVector();
    TestFixed();

    return 0;
}