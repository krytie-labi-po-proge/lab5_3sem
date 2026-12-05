#pragma once

#include "Utility.hpp"
#include <iostream>
#include <iomanip>
#include <memory>

class Noise {
public:
	Noise(int _n, double _scale, int _seed): n(_n), scale(_scale), seed(_seed) {}
	Noise(int _n, int _m, double _scale, int _seed): n(_n), m(_m), scale(_scale), seed(_seed) {}

	virtual void BuildMap(int octaves) {}
	virtual void Display() const {}
	virtual void DisplayASCII() const {}

	bool built = false;

	virtual ~Noise() = default;
protected:
	int n = -1;
	int m = -1;
	int scale = 32;
	int seed = 42;
};

class Noise1D: public Noise {
public:
	Noise1D(int _n, double _scale, int _seed): Noise(_n, _scale, _seed) {
		matrix = new double[n];
	}

	void BuildMap(int octaves) override {
		if (octaves < 1)
			throw std::runtime_error("Число октав не может быть меньше 0");

		for (size_t i = 0; i < n; i++) {
			double total = 0;
			double maxAmp = 0;

			for (size_t j = 0; j < octaves; j++) {
				double freq = pow(2.0, j);
				double amplitude = pow(0.25, j);
				double x = i * freq / scale;
				int intX = (int) x;
				double _x1 = utility::PseudoRandom(intX, seed);
				double _x2 = utility::PseudoRandom(intX + 1, seed);
				double fracX = x - intX;

				x = utility::CosineInterpolation(_x1, _x2, fracX);
				total += x * amplitude;
				maxAmp += amplitude;
			}

			matrix[i] = total / maxAmp;
		}

		built = true;
	}

	void Display() const override {
		if (!built) {
			std::cerr << "Карта не построена\n";
			return;
		}

		for (size_t i = 0; i < n; i++) {
			std::cout << std::setw(5) << matrix[i] << " ";
		}

		std::cout << std::endl;
	}

	void DisplayASCII() const override {
		if (!built) {
			std::cerr << "Карта не построена\n";
			return;
		}
		
		std::cout << "+";
		for (size_t i = 0; i < n*2; i++) {
			std::cout << "-";
		}
		std::cout << "+" << std::endl;

		std::cout << "|";
		for (size_t i = 0; i < n; i++) {
			std::cout << utility::ToASCII(matrix[i]);
		}
		std::cout << "|";

		std::cout << "+";
		for (size_t i = 0; i < n*2; i++) {
			std::cout << "-";
		}
		std::cout << "+" << std::endl;
	}

	int GetAt(int i) {
		if (!built) {
			std::cerr << "Карта не построена\n";
			return -1;
		}

		if (i >= n || i < 0) {
			std::cerr << "Некорректный индекс\n";
			return -1;
		}

		return matrix[i];
	}

	~Noise1D() {
		delete[] matrix;
	}

private:
	double* matrix = nullptr;
};

class Noise2D: public Noise {
public:
	Noise2D(int _n, int _m, double _scale, int _seed): Noise(_n, _m, _scale, _seed) {
		matrix = new double*[n];

		for (size_t i = 0; i < n; i++)
			matrix[i] = new double[m];
	}
	
	void BuildMap(int octaves) override {
		if (octaves < 1)
			throw std::runtime_error("Число октав не может быть меньше 1");

		for (size_t i = 0; i < n; i++){
			for (size_t j = 0; j < m; j++){
				double total = 0;
				double maxAmp = 0;

				for (size_t k = 0; k < octaves; k++){
					double freq = pow(2.0, k);
					double amplitude = pow(0.125, k);
					
					double x = i * freq / scale;
					int intX = (int) x;
					double fracX = x - intX;

					double y = j * freq / (scale * 2);
					int intY = (int) y;
					double fracY = y - intY;
					
					double v1 = utility::PseudoRandom2D(intX, intY, seed);
					double v2 = utility::PseudoRandom2D(intX+1, intY, seed);
					double v3 = utility::PseudoRandom2D(intX, intY+1, seed);
					double v4 = utility::PseudoRandom2D(intX+1, intY+1, seed);

					double i1 = utility::CosineInterpolation(v1, v2, fracX);
					double i2 = utility::CosineInterpolation(v3, v4, fracX);

					double val = utility::CosineInterpolation(i1, i2, fracY);

					total += val*amplitude;
					maxAmp += amplitude;
				}

				matrix[i][j] = total / maxAmp;
			}
		}

		built = true;
	}

	void Display() const override {
		if (!built) {
			std::cout << "Карта не построена\n";
			return;
		}

		for (size_t i = 0; i < n; i++){
			for (size_t j = 0; j < m; j++) {
				std::cout << std::setw(5) << matrix[i][j] << " ";
			}
			std::cout << std::endl;
		}
	}

	virtual void DisplayASCII() const override {
		if (!built) {
			std::cout << "Карта не построена\n";
			return;
		}
			
		std::cout << "+";
		for (size_t i = 0; i < m; i++) {
			std::cout << "-";
		}
		std::cout << "+" << std::endl;

		for (size_t i = 0; i < n; i++) {
			std::cout << "|";
			for (size_t j = 0; j < m; j++) {
				std::cout << utility::ToASCII(matrix[i][j]);
			}
			std::cout << "|" << std::endl;
		}

		std::cout << "+";
		for (size_t i = 0; i < m; i++) {
			std::cout << "-";
		}
		std::cout << "+" << std::endl;
	}

	double GetAt(int i, int j) {
		if (!built) {
			std::cerr << "Карта не построена\n";
			return -1;
		}

		if (i < 0 || i >= n || j < 0 || j >= m) {
			std::cerr << "Некорректный индекс\n";
			return -1;
		}

		return matrix[i][j];
	}

	~Noise2D() {
		for (size_t i = 0; i < n; i++)
			delete[] matrix[i];
		delete[] matrix;
	}

protected:
	double** matrix = nullptr;
};

class Terrain: public Noise2D {
public:
	Terrain(int _n, int _m, int _scale, int _seed, std::shared_ptr<Noise2D> temp): Noise2D(_n, _m, _scale, _seed) {
		temperature = temp;

		if (temperature->GetAt(_n-1, _m-1) == -1)
			throw std::runtime_error("Размеры шума для температур не соответствуют размерам ландшафта");
	};

	void DisplayASCII() const override {
		if (!built) {
			std::cerr << "Карта не построена\n";
			return;
		}
		
		std::cout << "+";
		for (size_t i = 0; i < m; i++) {
			std::cout << "-";
		}
		std::cout << "+\n";
		
		for (size_t i = 0; i < n; i++) {
			std::cout << "|";
			for (size_t j = 0; j < m; j++) {
				std::cout << utility::ToTerrain(matrix[i][j], temperature->GetAt(i, j)) << "\e[0m";
			}
			std::cout << "|\n";
		}

		std::cout << "+";
		for (size_t i = 0; i < m; i++){
			std::cout << "-";
		}
		std::cout << "+\n";
	}

	~Terrain() {
		temperature.reset();
	}

private:
	std::shared_ptr<Noise2D> temperature = nullptr;
};
