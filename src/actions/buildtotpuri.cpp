// Author:       pi-314159@GitHub
// License:      MIT

#include <actions/buildtotpuri.h>
#include <tools/urlencodedecode.h>

namespace ACTIONS {
    std::string BuildTotpUri(const tOTP_object& totp) {
        std::string issuer;
        std::string label = totp.tag;
        auto posColon = totp.tag.find("::");
        if (posColon != std::string::npos) {
            issuer = totp.tag.substr(0, posColon);
            label = totp.tag.substr(posColon + 2);
        }
        else {
            posColon = totp.tag.find(':');
            if (posColon != std::string::npos) issuer = totp.tag.substr(0, posColon);
        }

        std::string uri = "otpauth://totp/" + TOOLS::UrlEncodeDecode(label, true) + "?secret=" + totp.secret;
        if (totp.alg != "SHA1") {
            auto& tmpAlg = totp.alg;
            uri += "&algorithm=" + ((tmpAlg == "SHA2-256") ? "SHA256" : (tmpAlg == "SHA2-512") ? "SHA512" : tmpAlg);
        }
        if (totp.digits != 6) uri += "&digits=" + std::to_string(totp.digits);
        if (totp.period != 30) uri += "&period=" + std::to_string(totp.period);
        return uri + "&issuer=" + TOOLS::UrlEncodeDecode(issuer, true);
    }
}
