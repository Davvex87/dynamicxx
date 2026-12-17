#include <iostream>
#include <string>
#include "dynamicxx.hpp"

int main() {
	auto fail = [](const char* message) {
		std::cerr << "Dynamic test failed: " << message << std::endl;
		return 1;
	};

	Dynamic str(std::string{"Hello, world!"});
	if (!str.is_string())
		return fail("Should be a string, but said otherwise");
	std::cout << str.get<std::string>() << std::endl;

	Dynamic obj(Dynamic::Map{});
	obj["name"] = std::string{"Alice"};
	obj["age"] = 30;
	obj["tags"] = Dynamic::Vector{
		Dynamic(std::string{"a"}),
		Dynamic(std::string{"b"})
	};
	obj["data"] = Dynamic::Vector{
		Dynamic(1.0),
		Dynamic(2.0),
		Dynamic(3.0)
	};

	const int age = obj.at("age").get<int>();
	if (age != 30)
		return fail("could not read the age property");
	std::cout << "age: " << age << std::endl;

	const bool has_email = obj.contains("email");
	std::cout << "contains(\"email\"): " << std::boolalpha << has_email << std::endl;
	if (has_email)
		return fail("email should not exist");

	const std::string key = "name";
	if (!obj.contains(key))
		return fail("name should exist");

	const Dynamic& name = obj[key];
	if (!name.is_string() || name.get<std::string>() != "Alice")
		return fail("could not read the name property");
	std::cout << "name (using runtime key): " << name.get<std::string>() << std::endl;

	Dynamic& tags = obj["tags"];
	if (!tags.is_vector() || tags.size() != 2 ||
		tags[0].get<std::string>() != "a" ||
		tags[1].get<std::string>() != "b")
		return fail("tags array has unexpected contents");
	std::cout << "tags: [" << tags[0].get<std::string>() << ", "
		<< tags[1].get<std::string>() << "]" << std::endl;

	Dynamic& data = obj["data"];
	if (!data.is_vector() || data.size() != 3 ||
		!data[0].is_double() || data[0].get<double>() != 1.0)
		return fail("data array has unexpected contents");
	std::cout << "data: [" << data[0].get<double>() << ", "
		<< data[1].get<double>() << ", " << data[2].get<double>() << "]" << std::endl;

	size_t property_count = 0;
	obj.for_each([&property_count](const auto& property_name, const Dynamic& value) {
		(void)property_name;
		(void)value;
		++property_count;
	});
	if (property_count != 4)
		return fail("for_each did not visit every object property");
	std::cout << "for_each visited " << property_count << " properties" << std::endl;

	std::cout << "All Dynamic tests passed" << std::endl;
	return 0;
}
