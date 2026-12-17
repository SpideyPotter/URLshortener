#pragma once

#include <string>
#include <unordered_map>


class UrlStore {
  // two functions are needed
  public:
    std::string shorten(const std::string& url);
    std::string get_original(const std::string& code) const;

  private:
    std::unordered_map<std::string,std::string > Urls;
    unsigned long next_id = 1;
    // sequential ID generation + Base62 encoding.  thsi is the id used for generating the codes.  
};
