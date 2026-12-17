# Dynamicxx

A simple, light-weight, single header C++ implementation for dynamic objects. Great for JSON like anonymous structures and easily representing a set of basic types.

## Supported types:
- bool
- int
- double
- float
- Strings (`std::string`)
- Vectors/Dynamic Arrays (`std::vector<Dynamic>`)
- String Maps/Dictionaries (`std::unordered_map<std::string, Dynamic>`)

## Usage
`Dynamic` can represent a value of any type mentioned above.

```cpp
Dynamic myString(std::string{"Hello, World!"});
if (myString.is_string())
	std::cout << "Message: " << myString.get<std::string>() << std::endl;
else
	std::cout << "Dynamic object is not a string!" << std::endl;
```

And since it can represent a vector or a dictionary, you can use `Dynamic` as an anonymous structure, similar to the ones found in high level languages with garbage collection and reflection.

```cpp
Dynamic person(Dynamic::Map{});
person["age"] = 56;
person["hasValidPassport"] = true;
person["names"] = Dynamic::Vector{
	Dynamic(std::string{"Linux"}),
	Dynamic(std::string{"Benedict"}),
	Dynamic(std::string{"Torvalds"})
};

const int person_age = person.at("age").get<int>();
const bool has_valid_passport = person.at("hasValidPassport").get<bool>();
const Dynamic::Vector names = person.at("names").get<Dynamic::Vector>();
const std::string first_name = names.front().get<std::string>();

std::cout << "First name: " << first_name << '\n';
std::cout << "Last name: " << names.back().get<std::string>() << '\n';
std::cout << first_name << " is currently " << person_age << " years old.\n";
std::cout << "Valid passport: " << std::boolalpha << has_valid_passport << '\n';
```
