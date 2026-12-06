#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <omp.h>
#include <random>
#include <string>

// Throws numPoints random darts at the square [-1, 1] x [-1, 1] and returns how
// many landed inside the unit circle.
long long montecarlo(long long numPoints, unsigned seed) {
    const double radius = 1.0;
    long long inCircle = 0;

#pragma omp parallel reduction(+ : inCircle)
    {
        // Add the thread id to the seed so each thread gets a different seed
        int tid = omp_get_thread_num();

        // Mersenne Twister
        std::mt19937 gen(seed + tid);

        // Range [-1, 1]
        std::uniform_real_distribution<double> distro(-1.0, 1.0);

        // Split loop iterations among the threads
#pragma omp for
        for (long long i = 0; i < numPoints; i++) {
            double x = distro(gen);
            double y = distro(gen);

            // sqrt(x^2 + y^2) <= r -> x^2 + y^2 <= r
            double sumOfSq = x * x + y * y;

            if (sumOfSq <= radius * radius) {
                inCircle++;
            }
        }
    }

    return inCircle;
}

int main(int argc, char *argv[]) {
    // ./pi <N> <seed>
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <numPoints> <seed>\n";
        return 1;
    }

    long long generatePts = std::stoll(argv[1]);
    unsigned seed = std::stoul(argv[2]);

    auto start = std::chrono::steady_clock::now();
    long long numPts = montecarlo(generatePts, seed);
    auto end = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsed = end - start;
    double seconds = elapsed.count();

    const double PI = 3.14159265358979323846;
    double ourPi = ((double)numPts / generatePts) * 4;
    double error = std::abs(ourPi - PI);
    int threads = omp_get_max_threads();

    // CSV
    // threads,n,hits,pi,error,seconds
    std::cout << std::setprecision(10);
    std::cout << threads << "," << generatePts << "," << numPts << "," << ourPi
              << "," << error << "," << seconds << "\n";
}
