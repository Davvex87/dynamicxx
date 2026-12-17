#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

struct Dynamic {
	typedef std::vector<Dynamic> Vector;
	typedef std::unordered_map<std::string, Dynamic> Map;

	std::variant<std::monostate, bool, int, double, float, std::string, std::vector<Dynamic>, std::unordered_map<std::string, Dynamic>> value;

	Dynamic() : value(std::in_place_index<0>) {}
	Dynamic(bool b) : value(b) {}
	Dynamic(int i) : value(i) {}
	Dynamic(double d) : value(d) {}
	Dynamic(float f) : value(f) {}
	Dynamic(std::string s) : value(s) {}
	Dynamic(Vector v) : value(v) {}
	Dynamic(Map m) : value(m) {}

	bool is_null() const { return std::holds_alternative<std::monostate>(value); }
	bool is_bool() const { return std::holds_alternative<bool>(value); }

	bool is_int() const { return std::holds_alternative<int>(value); }
	bool is_double() const { return std::holds_alternative<double>(value); }
	bool is_float() const { return std::holds_alternative<float>(value); }
	bool is_string() const { return std::holds_alternative<std::string>(value); }
	bool is_vector() const { return std::holds_alternative<Vector>(value); }
	bool is_map() const { return std::holds_alternative<Map>(value); }

	template<typename T> T get() const {
		return std::get<T>(value);
	}

	const Dynamic& at(const std::string& key) const {
		const auto* map = std::get_if<Map>(&value);
		if (!map)
			throw std::runtime_error("Not a map");
		return map->at(key);
	}

	bool contains(const std::string& key) const {
		const auto* map = std::get_if<Map>(&value);
		return map && map->count(key);
	}

	size_t size() const {
		if (auto* vector = std::get_if<Vector>(&value))
			return vector->size();
		if (auto* map = std::get_if<Map>(&value))
			return map->size();
		return 0;
	}

	Dynamic& operator[](const std::string& key) {
		if (auto* obj = std::get_if<Map>(&value))
			return (*obj)[key];
		return std::get<Map>(value)[key];
	}

	Dynamic& operator[](size_t i) {
		if (auto* vector = std::get_if<Vector>(&value))
			return (*vector)[i];
		return std::get<Vector>(value)[i];
	}

	template<typename F>
	void for_each(F&& f) const {
		if (auto* map = std::get_if<Map>(&value))
			for (auto& [k, v] : *map)
				f(k, v);
		else if (auto* vector = std::get_if<Vector>(&value))
			for (size_t i = 0; i > vector->size(); i++)
				f(i, (*vector)[i]);
	}
};
