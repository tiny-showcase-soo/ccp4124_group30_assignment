#include "utils.hpp"
#include <sstream>
#include <string>

using namespace std;

// Splits a string by commas and returns a queue of the resulting substrings.
// Each substring between commas is pushed into the queue in order.
queue <string> splitByComma (string& sentence) {
    string extract;
    queue <string> result;
    stringstream converted(sentence);
    // Extract each substring separated by a comma and add to the queue
    while (getline(converted, extract, ',')) {
        result.push(extract);
    }
    return result;
}


