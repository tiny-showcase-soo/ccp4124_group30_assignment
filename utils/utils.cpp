#include "utils.hpp"
#include <sstream>
#include <string>

using namespace std;

queue <string> splitByComma (string& sentence) {
    string extract;
    queue <string> result;
    stringstream converted(sentence);
    while (getline(converted, extract, ',')) {
        result.push(extract);
    }
    return result;
}


