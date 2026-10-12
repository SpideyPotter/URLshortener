#include "Router.hpp"
#include "HttpRequest.hpp"
#include "HttpResponse.hpp"
#include <string>
#include <utility>

std::string Router::make_key(
                             const std::string& method,
                             const std::string& path)
   const{
   return  method+""+path;
};

void Router::add_route(
  const std::string& method,
  const std::string& path,
  Handler handler
){
  routes[make_key(method, path)] = std::move(handler);
}


HttpResponse Router::route(const HttpRequest& request)
const{
  std::string key = make_key(request.method, request.path);
  auto it = routes.find(key);

  if(it!= routes.end()){
    return it->second(request); // so it is an object in the map so second is literally the second item stored. here handleer is stored in the second object.also
                                // handler requires a request in its declaration .
  }

  HttpResponse response;
  response.status_code = 404;
  response.status_text = "Not Found";
  response.headers["Content-Type"] = "text/plain";
  response.body = "404 not found";

  return response;
  
}
