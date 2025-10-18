#include <iostream>
#include <algorithm>
#include <vector>
#include <map>
#include <string>
#include <numeric>
#include <fstream>
#include <sstream>
#include <memory>

#define _USE_MATH_DEFINES
#include <math.h>

struct user_data_t {
private:
	std::string name;
	std::string city;
	int age;
public:
	user_data_t(const std::string& name, int age, const std::string& city) : name(name), age(age), city(city) {}
public:
	std::string get_user_name() const { return name; }
	std::string get_user_city() const { return city; }
	std::string get_user_age() const { return std::to_string(age); }
};

class C_Base {
public:
	virtual void run() const
	{
		std::cout << "Base" << std::endl;
	}

	virtual ~C_Base() = default;
};

class C_Derived : public C_Base {
public:
	void run() const override
	{
		std::cout << "Derived" << std::endl;
	}

	virtual ~C_Derived() = default;
};

int sum_vector(const std::vector<int>& v) {
	return static_cast<int>(std::accumulate(v.begin(), v.end(), 0));
}

void bubble_sort(std::vector<int>& a) {
	for (int i = 0; i + 1 < a.size(); ++i)
		for (int j = 0; j + 1 < a.size() - i; ++j) 
			if (a[j] < a[j + 1]) 
				std::swap(a[j], a[j + 1]);
}

void insertion_sort(std::vector<int>& a) {
	for (int i = 1; i < a.size(); ++i) {
		int key = a[i];

		int j = i;

		while (j > 0 && a[j - 1] > key) {
			a[j] = a[j - 1];
			--j;
		}

		a[j] = key;
	}
}

std::vector<int> make_and_square(int x, int y, std::vector<int> z = {}) {
	z.push_back(x);
	z.push_back(y);

	for (auto& el : z)
		el = std::pow(el, el);

	return z;
}

std::map<std::string, std::string> parse_config_file(const std::string& path) {
	std::map<std::string, std::string> result;
	std::ifstream ifs(path);

	if (!ifs.is_open())
		return result;

	std::string content;
	std::string line;

	while (std::getline(ifs, line)) {

		if (!content.empty()) 
			content.push_back(',');

		content += line;
	}

	std::istringstream ss(content);
	std::string pair;

	while (std::getline(ss, pair, ',')) {

		auto eq = pair.find('=');

		if (eq == std::string::npos) 
			continue;

		std::string key = pair.substr(0, eq);
		std::string val = pair.substr(eq + 1);

		auto trim = [](std::string& s) {
			size_t a = s.find_first_not_of(" \t\r\n");
			size_t b = s.find_last_not_of(" \t\r\n");

			if (a == std::string::npos) 
				s.clear();
			else 
				s = s.substr(a, b - a + 1);
		};

		trim(key);
		trim(val);

		if (!key.empty()) 
			result.emplace(std::move(key), std::move(val));
	}

	return result;
}

namespace g_ctx {
	inline constexpr int massive[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
	inline static int i = 0;
	inline std::string datafile = "data.txt";

	inline constexpr std::string formated_user(const user_data_t& user) {
		return user.get_user_name() + " - age: " + user.get_user_age() + " - city: " + user.get_user_city();
	}
};

int main(int argc, char** argv) {
	std::srand(std::time(NULL));
	
	std::cout << "start" << std::endl;
	
	try {		

		std::vector<int> v1(g_ctx::massive, g_ctx::massive + 10);
		std::vector<int> v2 = v1;

		g_ctx::i = sum_vector(v1) * 3;

		auto x = make_and_square(1, 2), y = make_and_square(3, 4), z = make_and_square(5, 6);

		bubble_sort(v1);
		insertion_sort(v2);

		auto config = parse_config_file(g_ctx::datafile.c_str());

		std::string mode;
		
		if (argc > 1) 
			mode = argv[1];
		else if (config["mode"].empty())
			mode = "x";
		else 
			mode = config["mode"];

		if (mode == "x" || mode == "y" || mode == "z") 
			std::cout << "mode: " << mode << " | temp = " << g_ctx::i << " | length = " << v2.size() << " | math pi = " << M_PI << std::endl;
		else 
			std::cout << "unknown mode" << std::endl;
		
		std::cout << "final: g = " << g_ctx::i << " | v1 = " << v1.size() << " | v2 = " << v2.size() << " | x, y, z = " << x.size() << ", " << y.size() << ", " << z.size() << " | time = " << std::time(NULL) << " | math pi = " << M_PI << " | data file = " << g_ctx::datafile.c_str() << std::endl;

		std::unique_ptr<C_Base> b = std::make_unique<C_Derived>();
		b->run();

		user_data_t user{ "artem", 19, "kyiv" };
		std::cout << "user: " << g_ctx::formated_user(user) << std::endl;

		std::string small = "0123456789abcdef";
		std::cout << "buf = " << small << std::endl;

		int a = 3; 
		std::cout << "(a + 1 * a + 1) = " << std::pow(a + 1, a + 1) << std::endl; 
	} catch (const std::exception& ex) {
		std::cerr << "exception: " << ex.what() << std::endl;
		return 2;
	} catch (...) {
		std::cerr << "unknown exception" << std::endl;
		return 3;
	}

	std::cout << "done" << std::endl;

	return 0;
}