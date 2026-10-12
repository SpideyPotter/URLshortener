#pragma once

#include <functional>
#include <string>
#include <unordered_map>

#include "HttpRequest.hpp"
#include "HttpResponse.hpp"

class Router{
  public:
   using  Handler = std::function<HttpResponse(const HttpRequest&)>; // a callable that takes request abnd returns response

   void add_route(
     const std::string& method,
     const std::string& path,
     Handler handler
   );
  HttpResponse route(const HttpRequest& request) const;
  
  private:
    std::unordered_map<std::string, Handler> routes;

    std::string make_key(
      const std::string& method,
      const std::string& path
    ) const;



  
};
