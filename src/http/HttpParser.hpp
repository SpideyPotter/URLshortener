#pragma once

#include <string>

#include "HttpRequest.hpp"

class HttpParser{

  public:
    HttpRequest parse(const std::string& raw_request);
  /*
  function parse of class HttpParser returns HttpRequest object. 
  */
  
};
