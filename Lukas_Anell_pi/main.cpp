#include <iostream>
#include <random>

// Throws numPoints random darts at the square [-1, 1] x [-1, 1] and returns how
// many landed inside the unit circle.
long long montecarlo(long long numPoints) {
    const double radius = 1.0;
    long long inCircle = 0;

    // seed
    std::random_device random;

    // Mersenne Twister
    std::mt19937 gen(random());

    // Range [-1, 1]
    std::uniform_real_distribution<double> distro(-1.0, 1.0);

    for (long long i = 0; i < numPoints; i++) {
        double x = distro(gen);
        double y = distro(gen);

        // sqrt(x^2 + y^2) <= r -> x^2 + y^2 <= r
        double sumOfSq = x * x + y * y;

        if (sumOfSq <= radius * radius) {
            inCircle++;
        }
    }

    return inCircle;
}

int main() {
    long long generatePts = 100000000;
    long long numPts = montecarlo(generatePts);

    double ourPi = ((double)numPts / generatePts) * 4;
    std::cout << ourPi << "\n";
}
