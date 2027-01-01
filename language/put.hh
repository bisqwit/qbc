//$TOKEN        PUT
//$STATEMENT    [<STEP>] (N,N),A, <XOR>
//$NAME         B_PutImage($1,$2,$3,$4,B_Blit::Xor)

#include "macro/graphics_image.hh"

//$TOKEN        PUT
//$STATEMENT    [<STEP>] (N,N),A, <AND>
//$NAME         B_PutImage($1,$2,$3,$4,B_Blit::And)

#include "macro/graphics_image.hh"

//$TOKEN        PUT
//$STATEMENT    [<STEP>] (N,N),A, <OR>
//$NAME         B_PutImage($1,$2,$3,$4,B_Blit::Or)

#include "macro/graphics_image.hh"

//$TOKEN        PUT
//$STATEMENT    [<STEP>] (N,N),A, <PSET>
//$NAME         B_PutImage($1,$2,$3,$4,B_Blit::Pset)

#include "macro/graphics_image.hh"

//$TOKEN        PUT
//$STATEMENT    [<STEP>] (N,N),A, <PRESET>
//$NAME         B_PutImage($1,$2,$3,$4,B_Blit::Preset)

#include "macro/graphics_image.hh"

//$TOKEN        PUT
//$STATEMENT    [<STEP>] (N,N),A
//$NAME         B_PutImage($1,$2,$3,$4,B_Blit::Xor)

#include "macro/graphics_image.hh"

//$TOKEN        PUT
//$STATEMENT    F?,n?,V

#include <assert.h>
#include "macro/filedescriptor.hh"

    void B_StmtPUT(BAS_INT filenumber, BAS_LNG recnumber=-1)
    B_TRACE_BEGIN
    {
        auto i = fdmap.find(filenumber);
        if(i == fdmap.end()) B_ERROR(52); // bad file number
        auto& r = *i->second;
        if(!r.writable) B_ERROR(54);      // bad file mode
        if(r.fields.empty()) B_ERROR(40); // variable required

        std::vector<char> buffer(r.record_width);

        for(const auto& field: r.fields)
        {
            assert(field.offset + field.width <= buffer.size());
            if(field.width > field.target->size()) B_ERROR(50);
            std::copy( field.target->begin(),
                       field.target->begin() + field.width,
                       buffer.begin() + field.offset );
        }
        r.Transfer<true>(recnumber, buffer.data(), buffer.size());
    }
    B_TRACE_END(filenumber,recnumber)

    void B_StmtPUT(BAS_INT filenumber, BAS_LNG recnumber, const void* source, std::size_t bytes)
    B_TRACE_BEGIN
    {
        auto i = fdmap.find(filenumber);
        if(i == fdmap.end()) B_ERROR(52); // bad file number
        auto& r = *i->second;
        if(!r.writable) B_ERROR(54);      // bad file mode

        if(!r.fields.empty()) B_ERROR(56); // field statement active

        r.Transfer<true>(recnumber, source, bytes);
    }
    B_TRACE_END(filenumber,recnumber,bytes)

    static inline void B_StmtPUT(BAS_INT filenumber, BAS_LNG recnumber, const std::string& input)
        { B_StmtPUT(filenumber,recnumber, input.empty() ? nullptr : (const void*)&input[0], input.size()); }

    template<typename T>
    static inline void B_StmtPUT(BAS_INT filenumber, BAS_LNG recnumber, const T& source)
        {
            if constexpr(std::is_base_of_v<std::string, T>)
                B_StmtPUT(filenumber,recnumber,source.data(),source.size());
            else B_StmtPUT(filenumber,recnumber,&source,sizeof(source));
        }
