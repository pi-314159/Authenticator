// Author:       pi-314159@GitHub
// License:      MIT

#ifndef TOOLS__URLENCODEDECODE_H_
#define TOOLS__URLENCODEDECODE_H_

#include <string>
#include <string_view>

namespace TOOLS {
    std::string UrlEncodeDecode(std::string_view sv, bool encode, bool plusAsSpace = false);
}

#endif
