//$TOKEN        FIELD
//$STATEMENT    F,%N <AS> V

#include "macro/filedescriptor.hh"

    typedef std::pair<struct FileDescriptor&,std::size_t> B_FIELD_Temp;

    B_FIELD_Temp B_FIELD_Init(BAS_INT filenumber)
    {
        auto i = fdmap.find(filenumber);
        if(i == fdmap.end()) B_ERROR(52); // bad file number
        auto& r = *i->second;

        return { r, 0 };
    }

    template<B_WritableString String>
    B_FIELD_Temp B_FIELD(B_FIELD_Temp&& info, unsigned width, String& stringvar)
    {
        auto& r = info.first;
        std::size_t record_offset = info.second;
        if(record_offset + width > r.record_width) B_ERROR_ARGS(50,record_offset,width,r.record_width); // field overflow

        if constexpr(std::is_same_v<String, std::string>)
            stringvar.assign(width, ' ');
        else
        {
            if(width > stringvar.size()) B_ERROR(50);
            stringvar.clear();
        }
        r.fields.push_back({record_offset, width, &stringvar,
            [](const void* p) -> std::string_view { return *static_cast<const String*>(p); },
            [](void* p, std::string_view s) { *static_cast<String*>(p) = s; }});

        return { r, record_offset + width };
    }

    static inline void B_FIELD_Cont(const B_FIELD_Temp&) {}
    template<B_WritableString String, typename...T>
    static inline void B_FIELD_Cont(B_FIELD_Temp&& info,
                                    unsigned width, String& stringvar, T&&... rest)
    {
        B_FIELD_Cont(B_FIELD(std::move(info), width, stringvar), std::forward<T>(rest)...);
    }

    template<typename...T>
    static inline void B_StmtFIELD(BAS_INT filenumber, T&&... rest)
    B_TRACE_BEGIN
    {
        B_FIELD_Cont(B_FIELD_Init(filenumber), std::forward<T>(rest)...);
    }
    B_TRACE_END(filenumber)
