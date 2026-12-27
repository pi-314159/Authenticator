// Author:       pi-314159@GitHub
// License:      MIT

#ifndef ACTIONS__BUILDTOTPURI_H_
#define ACTIONS__BUILDTOTPURI_H_

#include <totp.h>

namespace ACTIONS {
    std::string BuildTotpUri(const tOTP_object& totp);
}

#endif
