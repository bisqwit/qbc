//$TOKEN        GET
//$STATEMENT    [<STEP>](N,N) - [<STEP>](N,N), A
//$NAME         B_GetImage($1,$2,$3,$4,$5,$6,$7)

#include "macro/graphics_image.hh"

//$TOKEN        GET
//$STATEMENT    F?,n?,V

#include <assert.h>
#include "macro/filedescriptor.hh"

    void B_StmtGET(BAS_INT filenumber, BAS_LNG recnumber=-1)
    B_TRACE_BEGIN
    {
        auto i = fdmap.find(filenumber);
        if(i == fdmap.end()) B_ERROR(52); // bad file number
        auto& r = *i->second;
        if(!r.readable) B_ERROR(54);      // bad file mode
        if(r.fields.empty()) B_ERROR(40); // variable required

        std::vector<char> buffer(r.record_width);

        r.Transfer<false>(recnumber, buffer.data(), buffer.size());

        for(const auto& field: r.fields)
        {
            assert(field.offset + field.width <= buffer.size());
            field.write(field.target, {buffer.data() + field.offset, field.width});
        }
    }
    B_TRACE_END(filenumber,recnumber)

//$MACRO GetVariable
#include "macro/filedescriptor.hh"

    void B_StmtGET(BAS_INT filenumber, BAS_LNG recnumber, void* target, std::size_t bytes)
    B_TRACE_BEGIN
    {
        auto i = fdmap.find(filenumber);
        if(i == fdmap.end()) B_ERROR(52); // bad file number
        auto& r = *i->second;
        if(!r.readable) B_ERROR(54);      // bad file mode

        if(!r.fields.empty()) B_ERROR(56); // field statement active

        r.Transfer<false>(recnumber, target, bytes);
    }
    B_TRACE_END(filenumber,recnumber,bytes)

    template<typename T>
        requires (B_WritableString<T> || !std::convertible_to<const T&, std::string_view>)
    static inline void B_StmtGET(BAS_INT filenumber, BAS_LNG recnumber, T& target)
        {
            if constexpr(B_WritableString<T>)
                B_StmtGET(filenumber,recnumber,target.data(),target.size());
            else B_StmtGET(filenumber,recnumber,&target,sizeof(target));
        }
