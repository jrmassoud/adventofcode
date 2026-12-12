#include "error.hpp"

Error::Error(std::string &&msg)
    : mData(std::make_unique<Error::Node>(std::move(msg), nullptr)) {}

Error Error::context(std::string &&msg) && {
    auto newHead =
        std::make_unique<Error::Node>(std::move(msg), std::move(mData));
    mData = std::move(newHead);
    return std::move(*this);
}

std::string Error::toString() const {
    std::string r;

    auto *data = mData.get();
    while (data != nullptr) {
        r += data->msg;
        if (data->next != nullptr) {
            r += ": ";
        }
        data = data->next.get();
    }

    return r;
}
