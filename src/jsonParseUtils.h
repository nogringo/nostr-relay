#pragma once

#include <tao/json.hpp>

#include "golpe.h"


template <typename Consumer>
using UntrustedNesting = tao::json::events::limit_nesting_depth<Consumer, 64>;

// For client JSON that the ingester's own depth limit can't see: inside a tag value, an HTTP header or a body
inline tao::json::value parseUntrustedJson(std::string_view s) {
    return tao::json::from_string<UntrustedNesting>(s);
}

inline const std::string &jsonGetString(const tao::json::value &v, std::string_view errMsg) {
    if (v.is_string()) return v.get_string();
    throw herr(errMsg);
}

inline uint64_t jsonGetUnsigned(const tao::json::value &v, std::string_view errMsg) {
    if (v.is_unsigned()) return v.get_unsigned();
    throw herr(errMsg);
}

inline const std::vector<tao::json::value> &jsonGetArray(const tao::json::value &v, std::string_view errMsg) {
    if (v.is_array()) return v.get_array();
    throw herr(errMsg);
}
