// Author:       pi-314159@GitHub
// License:      MIT

#include <tools/urlencodedecode.h>

#include <array>
#include <cstdint>

namespace TOOLS {
    std::string UrlEncodeDecode(std::string_view sv, bool encode, bool plusAsSpace) {
        static constexpr auto charTable = [] {
        /* Hex characters: 0–15
           Not change: 16
           Must encode: 17 */

            std::array<int8_t, 256> table{};
            table.fill(17);

            for (int i = '0'; i <= '9'; ++i) table[i] = i - '0';
            for (int i = 'A'; i <= 'F'; ++i) table[i] = i - 'A' + 10;
            for (int i = 'G'; i <= 'Z'; ++i) table[i] = 16;
            for (int i = 'a'; i <= 'f'; ++i) table[i] = i - 'a' + 10;
            for (int i = 'g'; i <= 'z'; ++i) table[i] = 16;
            table['-'] = 16;
            table['_'] = 16;
            table['.'] = 16;
            table['~'] = 16;

            return table;
        }();

        std::string out;
        if (encode) {
            constexpr char hexChars[] = "0123456789ABCDEF";
            std::size_t outSize = sv.size();
            for (unsigned char c: sv) outSize += (charTable[c] == 17) * 2;
            out.resize(outSize);
            char* dst = out.data();

            for (unsigned char c: sv) {
                if (charTable[c] < 17) {
                    *dst++ = c;
                } else {
                    *dst++ = '%';
                    *dst++ = hexChars[c >> 4];
                    *dst++ = hexChars[c & 0x0F];
                }
            }
        }
        else {
            out.resize(sv.size());
            char* dst = out.data();

            for (std::size_t i = 0; i < sv.size(); ++i) {
                unsigned char c = sv[i];
                if (c == '%' && i + 2 < sv.size()) {
                    int8_t hi = charTable[static_cast<unsigned char>(sv[i + 1])];
                    int8_t lo = charTable[static_cast<unsigned char>(sv[i + 2])];
                    if (hi < 16 && lo < 16) {
                        *dst++ = static_cast<char>((hi << 4) | lo);
                        i += 2;
                        continue;
                    }
                }
                *dst++ = (plusAsSpace && c == '+') ? ' ' : c;
            }
            out.resize(dst - out.data());
        }
        return out;
    }
}
