#include "HttpParser.hpp"

#include <sstream>

HttpRequest HttpParser::parse(const std::string& raw_request) {

    HttpRequest req;

    std::stringstream stream(raw_request);

    // Request line
    stream >> req.method;
    stream >> req.path;
    stream >> req.version;

    // Consume the rest of the request line
    std::string line;
    std::getline(stream, line);

    // Headers
    while (std::getline(stream, line)) {

        // Remove '\r' from CRLF
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        // Empty line = end of headers
        if (line.empty()) {
            break;
        }

        // Find ':'
        size_t colon = line.find(':');

        if (colon == std::string::npos) {
            continue;
        }

        std::string key = line.substr(0, colon);
        std::string value = line.substr(colon + 1);

        // Remove leading space
        if (!value.empty() && value[0] == ' ') {
            value.erase(0, 1);
        }

        req.headers[key] = value;
    }

    // Find body
    size_t body_start = raw_request.find("\r\n\r\n");

    if (body_start != std::string::npos) {

        body_start += 4;

        req.body = raw_request.substr(body_start);
    }

    return req;
}
