#include <iostream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

#include "http/HttpRequest.hpp"
#include "http/Router.hpp"
#include "network/TcpServer.hpp"
#include "http/HttpParser.hpp"
#include "http/HttpResponse.hpp"

int main() {
    TcpServer server(8080);
    server.start();

    HttpParser parser;
    Router router;

    // lets create em routes;

    router.add_route("GET", "/", [](const HttpRequest& request){ // so here we create our own handler .!!!!!!!!!
        HttpResponse response;
        response.status_code = 200;
        response.status_text = "OK";
        response.headers["content-type"] = "text/plain";
        response.body  = "Hi ho from the url shortner";
        return response;
 });

    router.add_route("GET", "/hello", [](const HttpRequest& request){
         HttpResponse reponse;
         reponse.status_code = 200;
         reponse.status_text = "OK";
         reponse.headers["content-type"] = "text/plain";
         reponse.body = " hi from the router";
         return reponse;
     });



    
    while(true){

    ClientConnection client = server.accept_request();

    if (client.fd == -1) {
        return 1;
    }

    HttpRequest request = parser.parse(client.request);

    std::cout << "Method: " << request.method << '\n';
    std::cout << "Path: " << request.path << '\n';
    std::cout << "Version: " << request.version << '\n';


    HttpResponse response = router.route(request);
    response.headers["Content-Length"] =
        std::to_string(response.body.size());

    std::string raw_response = response.serialize();

    // Send the complete response, handling partial sends.
    std::size_t sent = 0;

    while (sent < raw_response.size()) {
        ssize_t n = send(
            client.fd,
            raw_response.data() + sent,
            raw_response.size() - sent,
            0
        );

        if (n <= 0) {
            std::cerr << "Failed to send complete response\n";
            close(client.fd);
            return 1;
        }

        sent += static_cast<std::size_t>(n);
    }

    close(client.fd);
    }
    return 0;
}
