#include <iostream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

#include "http/HttpRequest.hpp"
#include "http/Router.hpp"
#include "network/TcpServer.hpp"
#include "http/HttpParser.hpp"
#include "http/HttpResponse.hpp"
#include "shortner/UrlStore.hpp"

int main() {
    TcpServer server(8080);
    server.start();

    HttpParser parser;
    Router router;

    // lets create em routes;

    router.add_route("GET", "/", [](const HttpRequest& request){ // so here we create our own handler .!!!!!!!!!
        HttpResponse response(200,"OK",{{"content-type","text/plain"}},"Hi ho from te url shortner");
        return response;
 });

    router.add_route("GET", "/hello", [](const HttpRequest& request){
         HttpResponse reponse(200,"OK",{{"content-type","text/plain"}},"Hello from url shortner");
         return reponse;
     });
    UrlStore urlstorage;
    

    router.add_route("POST", "/shorten",[&urlstorage](const HttpRequest& request){
             if(request.body.empty()){
                 return HttpResponse(400,"Bad Request",{{"content-type","text/pain"}},"URL cant be empty");
             }
             std::string coded  = urlstorage.shorten(request.body);
             return HttpResponse(201,"Url shortened",{{"content-type","plain/text"}},coded);
         } );
    router.add_route("GET", "original_url", [&urlstorage](const HttpRequest& request){
                 if(request.body.empty()){             
                 return HttpResponse(400,"Bad Request",{{"content-type","text/pain"}},"URL cant be empty");
                 }
                 std::string original_url = urlstorage.shorten(request.body);

             return HttpResponse(201,"Url shortened",{{"content-type","plain/text"}},original_url);
             });
   // router.add_route("GET", const std::string &path, Handler handler)



    
    while(true){

    ClientConnection client = server.accept_request();

    if (client.fd == -1) {
        return 1;
    }

    HttpRequest request = parser.parse(client.request);

//    std::cout << "Method: " << request.method << '\n';
//    std::cout << "Path: " << request.path << '\n';
//    std::cout << "Version: " << request.version << '\n';


    HttpResponse response = router.route(request);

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
