#include "HttpResponse.hpp"

std::string HttpResponse::serialize() const {

    std::string response;

    response += "HTTP/1.1 ";
    response += std::to_string(status_code);
    response += " ";
    response += status_text;
    response += "\r\n";

    for (const auto& [key, value] : headers) {

        response += key;
        response += ": ";
        response += value;
        response += "\r\n";
    }

    response += "\r\n";

    response += body;

    return response;
}
