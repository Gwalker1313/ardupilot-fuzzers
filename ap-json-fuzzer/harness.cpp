/*
 * AFL++ harness for ArduPilot's AP_JSON parser.
 *
 * Each input is parsed as a complete JSON document. Valid documents also
 * exercise value accessors and serialization, covering the parser's in-memory
 * representation as well as syntactic recognition.
 */
#include "AP_JSON.h"

#include <stdint.h>
#include <stdio.h>

#include <string>
#include <vector>

namespace {

volatile size_t result_sink;

void exercise_value(const AP_JSON::value &value)
{
    result_sink += value.evaluate_as_boolean();
    result_sink += value.contains(0);
    result_sink += value.contains("fuzz");
    result_sink += value.get(0).evaluate_as_boolean();
    result_sink += value.get("fuzz").evaluate_as_boolean();
    result_sink += value.to_str().size();

    if (value.is<AP_JSON::value::array>()) {
        const AP_JSON::value::array &array = value.get<AP_JSON::value::array>();
        for (const AP_JSON::value &item : array) {
            exercise_value(item);
        }
    } else if (value.is<AP_JSON::value::object>()) {
        const AP_JSON::value::object &object = value.get<AP_JSON::value::object>();
        for (const auto &item : object) {
            result_sink += item.first.size();
            exercise_value(item.second);
        }
    }
}

} // namespace

int main(void)
{
    std::vector<char> bytes;
    char buffer[4096];
    size_t count;

    while ((count = fread(buffer, 1, sizeof(buffer), stdin)) != 0) {
        bytes.insert(bytes.end(), buffer, buffer + count);
    }
    if (ferror(stdin)) {
        return 1;
    }

    AP_JSON::value root;
    const std::string input(bytes.begin(), bytes.end());
    if (AP_JSON::parse(root, input).empty()) {
        exercise_value(root);
    }
    return 0;
}
