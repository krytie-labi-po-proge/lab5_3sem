#include "PerlinNoise.hpp"
#include <memory>

void ClientCode(Noise&, int, int);

int main(int argc, char* argv[]){
	int scale = 32.0;
	int octaves = 4;
	int n = 75;
	int m = 150;
	int type = 1;
	int out = 1;
	int seed = 42;

	std::unique_ptr<Noise> noise;
	
	try {
		for (size_t i = 0; i < argc; i++) {
			std::string arg = argv[i];
			bool hasValue = (i+1 < argc);

			if (arg == "--scale" && hasValue)
				scale = std::stoi(argv[i+1]);
			else if (arg == "-n" && hasValue)
				n = std::stoi(argv[i+1]);
			else if (arg == "-m" && hasValue)
				m = std::stoi(argv[i+1]);
			else if (arg == "--type" && hasValue) {
				std::string t(argv[i+1]);

				if (t == "1D")
					type = 0;
				else if (t == "2D")
					type = 1;
				else if (t == "Terrain")
					type = 2;
				else {
					std::cerr << "Неизвестный тип вывода: " << t << std::endl;
					return 1;
				}
			}
			else if (arg == "--out" && hasValue) {
				std::string o(argv[i+1]);

				if (o == "ASCII")
					out = 1;
				else if (o == "NUM")
					out = 0;
				else {
					std::cerr << "Неизвестное значение --out: " << o << std::endl;
					return 1;
				}
			}
			else if (arg == "--octaves" && hasValue)
				octaves = std::stoi(argv[i+1]);
			else if (arg == "--seed" && hasValue) 
				seed = std::stoi(argv[i+1]);
		}
	
		if (scale < 1 || n < 1 || (m < 1 && type > 0))
			throw std::runtime_error("--scale, --n и --m (при --type > 0) не могут быть меньше 1");

		if (type == 0)
			noise = std::make_unique<Noise1D>(n, scale, seed);
		else if (type == 2) {
			std::shared_ptr<Noise2D> temperature = std::make_shared<Noise2D>(n, m, scale, seed + 3 * seed + 41);

			ClientCode(*temperature, octaves, -1);

			noise = std::make_unique<Terrain>(n, m, scale, seed, temperature);
		}
		else
			noise = std::make_unique<Noise2D>(n, m, scale, seed);

		ClientCode(*noise, octaves, out);
	}
	catch (std::runtime_error& e) {
		std::cerr << "Ошибка: " << e.what() << std::endl;
	}
}

void ClientCode(Noise& noise, int octaves, int out) {
	noise.BuildMap(octaves);

	if (out == 1)
		noise.DisplayASCII();
	else if (out == 0)
		noise.Display();
}
