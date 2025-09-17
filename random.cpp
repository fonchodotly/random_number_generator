#include <iostream>
#include <string>
#include <random>

// Random Character Generator using std::random_device
class RandomCharGenerator {
private:
    std::mt19937 rng; // Mersenne Twister engine
    std::uniform_int_distribution<size_t> dist; // Distribution for charset indices
    std::string charset; // Fixed subset of characters (digits and alphabets)

public:
    RandomCharGenerator(const std::string& subset) : charset(subset) {
        // Seed the Mersenne Twister with std::random_device for cryptographic randomness
        std::random_device rd;
        rng.seed(rd());
        // Set distribution range based on charset size
        dist = std::uniform_int_distribution<size_t>(0, charset.length() - 1);
    }

    // Generate a random sequence of specified length
    std::string generate(size_t length) {
        std::string result;
        result.reserve(length);
        for (size_t k = 0; k < length; ++k) {
            result.push_back(charset[dist(rng)]);
        }
        return result;
    }
};

int main() {
    // Define a fixed subset of characters (digits 0-9, letters a-z, A-Z)
    std::string subset = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    size_t length;

    // Prompt user for number of characters (length) using std::cin
    std::cout << "Enter the number of characters for the random sequence: ";
    while (!(std::cin >> length) || length == 0) {
        std::cout << "Invalid input! Please enter a positive number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    // Initialize random generator with fixed subset
    RandomCharGenerator rng(subset);

    // Generate and output the random sequence
    std::string random_sequence = rng.generate(length);
    std::cout << "Random Sequence (" << length << " characters): " << random_sequence << std::endl;

    return 0;
}
