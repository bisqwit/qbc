#include <cstdio>
#include <cstdlib> // abort, free
#include <cstddef>
#include <utility>

#if defined(__GLIBC__)
          }
# include <execinfo.h> /* GNU libc backtrace support */
namespace {
#endif

    extern "C"
    {
    int B_ERL_VALUE;
    int B_ERR_VALUE;
    void B_LibDone();
    }

    // Runtime primitives can attach evaluated arguments to the error.
    // The formatter runs only while recording an error, before any unwind.
    struct B_ErrorContextBase
    {
        inline static thread_local B_ErrorContextBase* current=nullptr;
        B_ErrorContextBase* const parent=current;
        B_ErrorContextBase() { current=this; }
        B_ErrorContextBase(const B_ErrorContextBase&)=delete;
        virtual ~B_ErrorContextBase() { current=parent; }
        virtual void describe(char*,std::size_t) const=0;
    };

    template<class Formatter>
    struct B_ErrorContext: B_ErrorContextBase
    {
        Formatter format;
        explicit B_ErrorContext(Formatter f): format(std::move(f)) {}
        void describe(char* out,std::size_t n) const override { format(out,n); }
    };

    struct B_ErrorSnapshot
    {
        const char* file=nullptr;
        const char* function=nullptr;
        unsigned line=0, contexts=0;
        char details[8][512];
#if defined(__GLIBC__)
        void* frames[64];
        int frame_count=0;
#endif
    };
    static thread_local B_ErrorSnapshot B_LastError;

    static void B_RecordError(int code,const char* file,unsigned line,const char* function)
    {
        B_ERR_VALUE=code;
        auto& err=B_LastError;
        err.file=file; err.line=line; err.function=function;
        err.contexts=0;
        for(auto* c=B_ErrorContextBase::current;
            c && err.contexts<sizeof(err.details)/sizeof(*err.details); c=c->parent)
        {
            auto& detail=err.details[err.contexts++];
            detail[0]=0;
            c->describe(detail,sizeof detail);
            detail[sizeof(detail)-1]=0;
        }
#if defined(__GLIBC__)
        err.frame_count=backtrace(err.frames,sizeof(err.frames)/sizeof(*err.frames));
#endif
    }

    extern "C" [[noreturn]] void B_Error_Terminate()
    {
        const auto& err=B_LastError;
        if(err.file)
            std::fprintf(stderr,"Runtime error raised in %s (%s:%u)\n",err.function,err.file,err.line);
        for(unsigned i=0;i<err.contexts;++i)
            std::fprintf(stderr,"  %s\n",err.details[i]);
#if defined(__GLIBC__)
        if(err.frame_count>0)
        {
            // These are the frames at B_ERROR, before the exception unwound
            // the primitive that raised the error.
            char** symbols=backtrace_symbols(err.frames,err.frame_count);
            std::fprintf(stderr,"Backtrace (at error):\n");
            for(int n=0;n<err.frame_count;++n)
                std::fprintf(stderr,"%4d -- %p (%s)\n",n,err.frames[n],symbols ? symbols[n] : "?");
            std::free(symbols);
        }
#endif
        B_LibDone();
        std::abort();
    }
