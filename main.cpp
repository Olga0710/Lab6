#include "CoroutineGenerator.h" 
#include <iostream>
#include <optional>

using namespace std;

int main()
{
    const int MIN_RANGE = 1;
    const int MAX_RANGE = 256;
    const int DIFF_THRESHOLD = 16;

   auto generator = random_sequence_generator(
        MIN_RANGE,
        MAX_RANGE,
        DIFF_THRESHOLD
    );

    int generated_count = 0;
    optional<int> next_val;
    while ((next_val = generator.next()))
    {
        generated_count++;
        cout << "#" << generated_count << ". Number generated: " << next_val.value() << "\n";
    }
    cout << "Generation complete. Numbers generated: " << generated_count << ".\n";

    return 0;
}