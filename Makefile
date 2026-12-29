.PHONY: test firmware
test:
	@mkdir -p build
	$(CXX) -std=c++14 -Wall -Wextra -Itests/stubs -Iinclude tests/pet.cpp src/PetModel.cpp -o build/pet
	./build/pet
firmware:
	pio run -e esp32dev
