#pragma once

#include <memory>
#include <string>

class Error {
  public:
    Error(std::string &&msg);

    Error context(std::string &&msg) &&;
    std::string toString() const;

  private:
    struct Node {
        std::string msg;
        std::unique_ptr<Node> next;
    };

    std::unique_ptr<Node> mData;
};
