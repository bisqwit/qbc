#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>

#define VARPTR_TAG_List_Num(t) \
    t(VARPTR_TAG_BYTE, 1, BAS_BYTE) t(VARPTR_TAG_UBYTE, 129, BAS_UBYTE) \
    t(VARPTR_TAG_INT,  2, BAS_INT)  t(VARPTR_TAG_UINT,  130, BAS_UINT) \
    t(VARPTR_TAG_SNG,  4, BAS_SNG) \
    t(VARPTR_TAG_OFFS, 5, BAS_OFFS) t(VARPTR_TAG_UOFFS, 133, BAS_UOFFS) \
    t(VARPTR_TAG_FLT,  6, BAS_FLT) \
    t(VARPTR_TAG_DBL,  8, BAS_DBL) \
    t(VARPTR_TAG_LNG, 20, BAS_LNG)  t(VARPTR_TAG_ULONG, 148, BAS_ULONG)
#define VARPTR_TAG_List_Str(t) \
    t(VARPTR_TAG_STR,  3, std::string)

enum {
      #define t(t,v,type) t = v,
      VARPTR_TAG_List_Num(t)
      VARPTR_TAG_List_Str(t)
      #undef t
      VARPTR_LENGTH = (1 + (sizeof(std::uintptr_t)))
     };
    /* QB64 uses INT64=5, BIT=64+n , but for now we don't support them */

    // A native address in an arbitrary BASIC string is not sufficient proof
    // of its type. Only accept address/tag pairs issued by VARPTR$. As with
    // VARPTR itself, the program must keep the referenced variable alive.
    struct B_VarptrType
    {
        unsigned char tag;
        std::size_t width; // Nonzero for inline, fixed-width string storage.
    };
    static std::unordered_map<std::uintptr_t, B_VarptrType> B_VarptrTypes;

    struct VarptrToken
    {
        unsigned char tag;
        std::uintptr_t address;
        std::size_t width;

        VarptrToken(std::string_view text, std::size_t pos)
        {
            if(pos > text.size() || text.size()-pos < VARPTR_LENGTH) B_ERROR_ARGS(5,pos,text);
            tag = (unsigned char)text[pos];
            address = 0;
            for(std::size_t i=0; i<sizeof(address); ++i)
                address |= std::uintptr_t((unsigned char)text[pos+1+i]) << (8*i);
            auto it = B_VarptrTypes.find(address);
            if(!address || it == B_VarptrTypes.end() || it->second.tag != tag) B_ERROR_ARGS(5,pos,tag,address);
            width = it->second.width;
        }

        template<typename T>
        const T& read(std::size_t& pos) const
        {
            pos += VARPTR_LENGTH;
            return *reinterpret_cast<const T*>(address);
        }
    };
