#include "HttpResponse.hpp"
#include <string>


    
    HttpResponse::HttpResponse(int code,std::string text,std::unordered_map<std::string, std::string> header,std::string nbody)
    :status_code(code),status_text(text),headers(header),body(nbody)
    {
        
    }

std::string HttpResponse::serialize() {

    std::string response;

    response += "HTTP/1.1 ";
    response += std::to_string(status_code);
    response += " ";
    response += status_text;
    response += "\r\n";
    headers["content-length"] = std::to_string(body.size());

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
