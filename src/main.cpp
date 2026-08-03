#include "Application.hpp"

#include <charconv>
#include <cstring>
#include <iostream>

namespace
{
bool parsePositiveInt(const char* text, int& value)
{
    const char* end = text + std::strlen(text);
    const auto [parsedEnd, error] = std::from_chars(text, end, value);
    return error == std::errc{} && parsedEnd == end && value > 0;
}

void printUsage(const char* executable)
{
    std::cout << "Usage: " << executable << " [--benchmark] [--width N] [--height N] "
              << "[--warmup N] [--frames N]\n";
}
}

int main(int argc, char* argv[])
{
    BenchmarkOptions benchmark;
    for (int argument = 1; argument < argc; ++argument)
    {
        const char* option = argv[argument];
        if (std::strcmp(option, "--help") == 0)
        {
            printUsage(argv[0]);
            return 0;
        }
        if (std::strcmp(option, "--benchmark") == 0)
        {
            benchmark.enabled = true;
            continue;
        }

        int* destination = nullptr;
        if (std::strcmp(option, "--width") == 0)
        {
            destination = &benchmark.width;
        }
        else if (std::strcmp(option, "--height") == 0)
        {
            destination = &benchmark.height;
        }
        else if (std::strcmp(option, "--warmup") == 0)
        {
            destination = &benchmark.warmupFrames;
        }
        else if (std::strcmp(option, "--frames") == 0)
        {
            destination = &benchmark.measuredFrames;
        }

        if (destination == nullptr || ++argument >= argc ||
            !parsePositiveInt(argv[argument], *destination))
        {
            std::cerr << "Invalid benchmark argument: " << option << '\n';
            printUsage(argv[0]);
            return 1;
        }
    }

    if (!benchmark.enabled && argc > 1)
    {
        std::cerr << "Benchmark options require --benchmark.\n";
        printUsage(argv[0]);
        return 1;
    }

    Application application(benchmark);
    return application.run();
}
