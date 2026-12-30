#ifndef WEBAPI_JSON_H
#define WEBAPI_JSON_H

#include <string>

#include <ArduinoJson.h>

#include "webapi.pb.h"

// Converts each message in webapi.proto to and from JSON. Implemented in config_utils.cpp.
namespace WebApi {
    // Missing properties are ignored: check the has_XXX flags
    // Type mismatches, buffer overruns or illegal enum values cause an error
#define WEBAPI_JSON_DECL(structtype) \
    std::string toJSON(const structtype& message); \
    bool fromJSON(structtype& message, JsonObjectConst jsonObject);

    WEBAPI_MESSAGES_GP2040(WEBAPI_JSON_DECL)
#undef WEBAPI_JSON_DECL
}

#endif
