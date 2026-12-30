//$TOKEN        GET
//$STATEMENT    [<STEP>](N,N) - [<STEP>](N,N), A

    template<typename Data>
    void B_StmtGET(bool step1, double x1,double y1,
                   bool step2, double x2,double y2, Data& data)
    {
        #warning "FIXME: GET (graphics) is not implemented"
    }

//$TOKEN        GET
//$STATEMENT    F?,n?,V

#include <assert.h>
#include "macro/filedescriptor.hh"

    void B_StmtGET(BAS_INT filenumber, BAS_LNG recnumber=-1)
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
            /*fprintf(stderr, "Field offset %u, width %u, buffer is %u, target (%p) is %u(%s)\n",
                (unsigned)field.offset, (unsigned)field.width,
                (unsigned)buffer.size(), field.target, (unsigned)field.target->size(), field.target->c_str());*/

            assert(field.offset + field.width <= buffer.size());
            field.target->assign( &buffer[field.offset], field.width );
        }
    }

    void B_StmtGET(BAS_INT filenumber, BAS_LNG recnumber, void* target, std::size_t bytes)
    {
        auto i = fdmap.find(filenumber);
        if(i == fdmap.end()) B_ERROR(52); // bad file number
        auto& r = *i->second;
        if(!r.readable) B_ERROR(54);      // bad file mode

        if(!r.fields.empty()) B_ERROR(56); // field statement active

        r.Transfer<false>(recnumber, target, bytes);
    }

    static inline void B_StmtGET(BAS_INT filenumber, BAS_LNG recnumber, std::string& target)
        { B_StmtGET(filenumber,recnumber, target.empty() ? nullptr : (void*)&target[0], target.size()); }

    template<typename T>
    static inline void B_StmtGET(BAS_INT filenumber, BAS_LNG recnumber, T& target)
        {
            if constexpr(std::is_base_of_v<std::string, T>)
                B_StmtGET(filenumber,recnumber,target.data(),target.size());
            else B_StmtGET(filenumber,recnumber,&target,sizeof(target));
        }
