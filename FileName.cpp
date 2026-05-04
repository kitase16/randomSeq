#include <iostream>
#include <cstdint>
#include <exception>
#include <future>

enum { Yes, No, Maybe, None };


auto Div(std::intmax_t a, std::intmax_t b) -> std::intmax_t {
	if (b == 0) {
		std::cout << "Attempted to divide " << a << " by zero." << std::endl;
		throw std::runtime_error("Division by zero");
	}
	return a / b;
}

template<typename T>
T MLeft(T N) {

	T Ar[] = { 1,2,3,0 };

	std::size_t i = 0;
	for (i; (N >> i) > 0; i++) {}

	try {
		return Div(N + Ar[N % 4], Ar[i % 4]);
	}
	catch (std::exception& e) {
		std::cerr << "Exception: " << e.what() << std::endl;
	}
	return -1;
}

template<typename T>
T MRight(T N) {
	T Ar[] = { 1,2,3,0 };
	std::size_t i = 0;
	for (i; (N >> i) > 0; i++) {}
	try {
		return Div(N - Ar[N % 4], Ar[i % 4]);
	}
	catch (std::exception& e) {
		std::cerr << "Exception: " << e.what() << std::endl;
	}

	return -1;
}

template<typename T>
T MCenter(T N) {
	T Ar[] = { 1,2,3,0 };

	if (N == Yes) {
		return N * Ar[N % 4];
	}
	if (N == No) {
		return N >> 8;
	}
	if (N == Maybe) {
		return	-1;
	}
	T r = MRight(N);
	T l = MLeft(N);

	try {
		T r = MRight(Div(N, Ar[N % 4]));
		T l = MLeft(Div(N, Ar[r % 4]));
	}
	catch (std::exception& e) {
		std::cerr << "Exception: " << e.what() << std::endl;
	}
	if ((l + r) == 0) { return static_cast<std::intmax_t>(0); }

	if (N > 16) {
		if (N >> 31) { return N % 3; }
		else {
			return N % 5;
		}
	}
	return MCenter((r + l)) + 1;

}

int main() {
	std::intmax_t N = 0;
	std::intmax_t V = 0;
	for (int i = 0; i < 1024; i++) {
		std::cout << "Input: " << i << " Output: ";
		V= MCenter<char>(i);
		std::cout << V << std::endl;

		N += V;



		/** /std::async([i]() {
			std::cout << "Input: " << i << " Output: ";
			std::cout << MCenter<char>(i) << std::endl;
		});
		/**/
	}

	std::cout << "Total: " << N << std::endl;
} 