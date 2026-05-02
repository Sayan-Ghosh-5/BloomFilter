#include <iostream>
#include <bitset>
#include <vector>
#include <string>
#include <functional> // std::hash
#include <cstdint>    // For uint64_t , uint32_t
#include <chrono>
#include <random>

using namespace std;

template <size_t M, size_t K>
class BloomFilter
{
private:
    std::bitset<M> bit_array;

    std::vector<size_t> get_hash_indices(const std::string &item) const
    {
        std::vector<size_t> indices;
        indices.reserve(K);

        // 1. Get the single 64-bit master hash
        uint64_t master_hash = std::hash<std::string>{}(item);

        // 2. Split it into two 32-bit hashes
        uint32_t hash1 = master_hash >> 32;
        uint32_t hash2 = static_cast<uint32_t>(master_hash);

        // 3. Apply Kirsch-Mitzenmacher's algorithm
        for (size_t i = 0; i < K; i++)
        {

            // We use size_t here to prevent overflow before the modulo
            size_t index = (hash1 + (i * hash2)) % M;
            indices.push_back(index);
        }

        return indices;
    }

public:
    void add(const std::string &item)
    {

        std::vector<size_t> indices = get_hash_indices(item);
        for (size_t index : indices)
        {
            bit_array.set(index);
        }
    }

    bool check(const std::string &item)
        const
    {
        std::vector<size_t> indices = get_hash_indices(item);
        for (size_t index : indices)
        {
            if (!bit_array.test(index))
            {
                return false;
            }
        }
        return true;
    }
};

std::vector<std::string> generate_mock_ips(int count, int seed)
{
    std::vector<std::string> ips;
    ips.reserve(count);

    // Fast random number generation
    std::mt19937 rng(seed); // Seeded for reproducibility
    std::uniform_int_distribution<int> dist(1, 255);

    for (int i = 0; i < count; ++i)
    {
        std::string ip = std::to_string(dist(rng)) + "." +
                         std::to_string(dist(rng)) + "." +
                         std::to_string(dist(rng)) + "." +
                         std::to_string(dist(rng));
        ips.push_back(ip);
    }
    return ips;
}

int main()
{
    const int N = 1000000;

    // Create the properly sized filter (1M items, 1% target error rate)
    BloomFilter<9585058, 7> filter;

    std::cout << "Generating datasets...\n";
    // Seed 42 for the inserted data
    std::vector<std::string> inserted_ips = generate_mock_ips(N, 42);

    // Seed 99 for the completely unique test data!
    std::vector<std::string> test_ips = generate_mock_ips(N, 99);
    // Million DIFFERENT IPs

    // --- BENCHMARK INSERTION ---
    auto start_insert = std::chrono::high_resolution_clock::now();

    for (const auto &ip : inserted_ips)
    {
        filter.add(ip);
    }

    auto end_insert = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> insert_duration = end_insert - start_insert;

    std::cout << "Inserted " << N << " items in " << insert_duration.count() << " seconds.\n";

    // --- BENCHMARK FALSE POSITIVES ---
    int false_positives = 0;

    auto start_check = std::chrono::high_resolution_clock::now();

    for (const auto &ip : test_ips)
    {
        if (filter.check(ip))
        {
            false_positives++;
        }
    }

    auto end_check = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> check_duration = end_check - start_check;

    double actual_fp_rate = (static_cast<double>(false_positives) / N) * 100.0;

    std::cout << "Checked " << N << " items in " << check_duration.count() << " seconds.\n";
    std::cout << "False Positives: " << false_positives << " out of " << N << "\n";
    std::cout << "Actual False Positive Rate: " << actual_fp_rate << "%\n";

    return 0;
}