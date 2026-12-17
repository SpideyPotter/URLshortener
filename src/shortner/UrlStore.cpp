#include "UrlStore.hpp"
#include <string>

std::string UrlStore::shorten(const std::string& original_url){
  const std::string characters = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
  std::string code;

  unsigned long  id = next_id++;

  while(id>0){
    code+= characters[id % characters.size()];
    id/=characters.size();
  }
  Urls[code]= original_url; 
  return code;
}


std::string UrlStore::get_original(const std::string& code) const{
  // check if code is in set
  auto it = Urls.find(code);
  if(it == Urls.end()){
    return "";
  }
  return it->second;
}
