#pragma once

#include <cmath>
#include <stdlib.h>
#include <math.h>
#include <cstdint>
#include <string>
#include <iostream>

#define LIMIT 0.7

namespace utility {
	double PseudoRandom2D(int x, int y, int seed) {
    	uint32_t n = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + (uint32_t) seed * 12345u;

    	n = (n ^ (n >> 13)) * 1274126177u;
    	n ^= n >> 16;

    	return (double) n / 4294967295.0;
	}

	double PseudoRandom(int x, int seed) {
		uint32_t n = x + (uint32_t) seed * 12345u;
		n = (n<<13) ^ n;
    	return (double) ( (n * (n * n * 15731 + 789221) + 1376312589) & 0x7fffffff) / 2147483647.0;
	}

	double CosineInterpolation(double a, double b, double x) {
		double ft = x * 3.1415927;
		double f = (1 - cos(ft)) * 0.5;

		return a * (1-f) + b*f;
	}

	char ToASCII(double x) {
		int tier = floor(x*16);

		switch(tier){
			case 0: return '.';
			case 1: return '.';
			case 2: return '\'';
			case 3: return '\"';
			case 4: return ',';
			case 5: return '`';
			case 6: return '-';
			case 7: return '=';
			case 8: return '+';
			case 9: return '*';
			case 10: return '>';
			case 11: return 'x';
			case 12: return '$';
			case 13: return '#';
			case 14: return 'H';
			case 15: return 'B';
			case 16: return 'B';
			default: return ' ';
		}
	}

	char ToTerrain(double x, double temp) {
		char out = ToASCII(x);
		bool colored = false;

		switch (out){
			case '.': std::cout << "\e[38;5;19m"; colored = true; break;
			case '\'': std::cout << "\e[38;5;33m"; colored = true; break;
			case '\"': std::cout << "\e[38;5;75m"; colored = true; break;
			case 'B': std::cout << "\e[38;5;255m"; colored = true; break;
			case 'H': std::cout << "\e[38;5;252m"; colored = true; break;
			case '#': std::cout << "\e[38;5;248m"; colored = true; break;
			case '$': std::cout << "\e[38;5;240m"; colored = true; break;
			default: break;
		}

		if (temp >= LIMIT && !colored){
			switch (out){
				case ',': std::cout << "\e[38;5;222m"; break;
				case '`': std::cout << "\e[38;5;221m"; break;
				case '-': std::cout << "\e[38;5;220m"; break;
				case '=': std::cout << "\e[38;5;178m"; break;
				case '+': std::cout << "\e[38;5;136m"; break;
				case '*': std::cout << "\e[38;5;137m"; break;
				case '>': std::cout << "\e[38;5;95m"; break;
				case 'x': std::cout << "\e[38;5;94m"; break;
			}
		}
		else if (!colored){
			switch (out) {
				case ',': std::cout << "\e[38;5;192m"; break;
				case '`': std::cout << "\e[38;5;150m"; break;
				case '-': std::cout << "\e[38;5;107m"; break;
				case '=': std::cout << "\e[38;5;70m"; break;
				case '+': std::cout << "\e[38;5;64m"; break;
				case '*': std::cout << "\e[38;5;58m"; break;
				case '>': std::cout << "\e[38;5;59m"; break;
				case 'x': std::cout << "\e[38;5;238m"; break;
			}
		}

		return out;
	}
}
