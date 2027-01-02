#include <cstdio>
#include <cstdlib> // abort, free
#include <cstddef>
#include <utility>
#include <charconv>
#include <optional>
#include <string_view>
#include <type_traits>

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

    struct B_ErrorEv {};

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

    [[gnu::cold,gnu::noinline]]
    static void B_RecordError(int code,const char* file,unsigned line,const char* function)
    {
        B_ERR_VALUE=code;
        auto& err=B_LastError;
        err.file=file; err.line=line; err.function=function;
        err.contexts=0;
#if defined(__GLIBC__)
        err.frame_count=backtrace(err.frames,sizeof(err.frames)/sizeof(*err.frames));
#endif
    }

    // The following routines are called only from error paths. Keep the
    // snapshot bounded and avoid allocations or arbitrary user conversions.
    class B_ErrorWriter
    {
        char* out;
        std::size_t capacity, used=0;
    public:
        B_ErrorWriter(char* p,std::size_t n): out(p), capacity(n) { if(n) out[0]=0; }
        void append(std::string_view text) noexcept
        {
            if(!capacity) return;
            for(char c: text)
            {
                if(used+1 >= capacity) break;
                out[used++]=c;
            }
            out[used]=0;
        }
        void value(std::string_view text) noexcept
        {
            append("\"");
            constexpr std::size_t limit=64;
            constexpr char hex[]="0123456789ABCDEF";
            for(std::size_t i=0; i<text.size() && i<limit; ++i)
            {
                unsigned char c=text[i];
                if(c=='"' || c=='\\')
                {
                    char escaped[]={'\\',char(c)};
                    append({escaped,2});
                }
                else if(c<32 || c>=127)
                {
                    char escaped[]={'\\','x',hex[c>>4],hex[c&15]};
                    append({escaped,4});
                }
                else append({text.data()+i,1});
            }
            append("\"");
            if(text.size()>limit)
            {
                append("... ("); value(text.size()); append(" bytes)");
            }
        }
        void value(const char* text) noexcept
        {
            if(text) value(std::string_view(text));
            else append("<null>");
        }
        template<class T> requires std::is_arithmetic_v<T>
        void value(T n) noexcept
        {
            if constexpr(std::is_same_v<T,bool>) append(n ? "1" : "0");
            else
            {
                char buf[64];
                auto result=std::to_chars(buf,buf+sizeof buf,n);
                if(result.ec==std::errc{}) append({buf,std::size_t(result.ptr-buf)});
                else append("<?>");
            }
        }
        template<class T> requires std::is_enum_v<T>
        void value(T n) noexcept { value(static_cast<std::underlying_type_t<T>>(n)); }
        template<class T> void value(const std::optional<T>& n) noexcept
        {
            if(n) value(*n);
            else append("<omitted>");
        }
    };

    // Names are stringized once by the preprocessor. Since the trace
    // macros accept simple parameter/local identifiers, a comma-separated
    // list can be split here, on the exceptional path only.
    template<class... T>
    [[gnu::cold,gnu::noinline]]
    static void B_StoreErrorArgs(const char* function,std::string_view names,T... values) noexcept
    {
        auto& err=B_LastError;
        if(err.contexts >= sizeof(err.details)/sizeof(*err.details)) return;
        auto& detail=err.details[err.contexts++];
        B_ErrorWriter writer(detail,sizeof detail);
        writer.append(function);
        writer.append("(");
        bool first=true;
        auto emit=[&](const auto& value) {
            if(!first) writer.append(", ");
            first=false;
            auto comma=names.find(',');
            auto name=names.substr(0,comma);
            if(auto start=name.find_first_not_of(" \t"); start!=name.npos)
                name=name.substr(start,name.find_last_not_of(" \t")-start+1);
            writer.append(name);
            writer.append("=");
            writer.value(value);
            names=comma==names.npos ? std::string_view{} : names.substr(comma+1);
        };
        (emit(values),...);
        writer.append(")");
    }

    // Pass numeric values by value to the cold formatter so the catch does
    // not require addressable slots for each scalar. Borrow string data,
    // rather than copying strings or allocating while handling an error.
    template<class T> requires (std::is_arithmetic_v<T> || std::is_enum_v<T>)
    constexpr T B_ErrorValue(T value) noexcept { return value; }
    template<class T> requires std::is_arithmetic_v<T>
    constexpr std::optional<T> B_ErrorValue(std::optional<T> value) noexcept { return value; }
    inline std::string_view B_ErrorValue(std::string_view value) noexcept { return value; }
    inline const char* B_ErrorValue(const char* value) noexcept { return value; }

    template<class... T>
    [[gnu::always_inline]]
    static inline void B_AppendErrorArgs(const char* function,std::string_view names,const T&... values) noexcept
    {
        B_StoreErrorArgs(function,names,B_ErrorValue(values)...);
    }

    [[maybe_unused,noreturn,gnu::cold,gnu::noinline]]
    static void B_RaiseError(int code,const char* file,unsigned line,const char* function)
    {
        B_RecordError(code,file,line,function);
        throw B_ErrorEv{};
    }

    template<class... T>
    [[noreturn,gnu::cold,gnu::noinline]]
    static void B_RaiseErrorArgsImpl(int code,const char* file,unsigned line,const char* function,
                                    std::string_view names,T... values)
    {
        B_RecordError(code,file,line,function);
        B_StoreErrorArgs(function,names,values...);
        throw B_ErrorEv{};
    }

    template<class... T>
    [[noreturn,gnu::always_inline]]
    static inline void B_RaiseErrorArgs(int code,const char* file,unsigned line,const char* function,
                                        std::string_view names,const T&... values)
    {
        B_RaiseErrorArgsImpl(code,file,line,function,names,B_ErrorValue(values)...);
    }

    // A native function-try-block. The arguments stay unevaluated until
    // the catch handler is entered; no scope object or TLS push/pop is
    // executed on entry/return. Only the BASIC exception is intercepted.
    #define B_TRACE_BEGIN try
    #define B_TRACE_END(...) \
        catch(const B_ErrorEv&) \
        { \
            B_AppendErrorArgs(__func__,#__VA_ARGS__ __VA_OPT__(,) __VA_ARGS__); \
            throw; \
        }

    #define B_ERROR(code) B_RaiseError((code),__FILE__,__LINE__,__func__)

    // Hot checks need not use a function-try-block at all. The values
    // are inspected only in the already-taken error branch.
    #define B_ERROR_ARGS(code,...) \
        B_RaiseErrorArgs((code),__FILE__,__LINE__,__func__,#__VA_ARGS__ __VA_OPT__(,) __VA_ARGS__)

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
