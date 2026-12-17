cmake_minimum_required(VERSION 3.16)

project(Url_Shortener_OldSchool)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(
    Url_Shortener
    src/main.cpp
    src/network/TcpServer.cpp
    src/http/HttpParser.cpp
    src/http/HttpResponse.cpp
    src/http/Router.cpp
    src/shortner/UrlStore.cpp
)
