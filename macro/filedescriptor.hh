#include <vector>
#include <map>
#include <unistd.h>
#include <limits>
#include <memory>
#include <cstdio>
#include "macro/qbfpstream.hh"
#include "macro/qbfistream.hh"

    struct FileDescriptor
    {
        int fd; // system filedescriptor
        struct CloseFile
        {
            void operator()(FILE* file) const noexcept { std::fclose(file); }
        };
        using Owner = std::unique_ptr<FILE, CloseFile>;
        Owner stream;
        QbFPstream fpout;
        QbFIstream fpin;

        std::size_t record_width;

        struct Field
        {
            std::size_t offset;
            std::size_t width;
            // FIELD binds a variable, whose string buffer may move before PUT.
            void* target;
            std::string_view (*read)(const void*);
            void (*write)(void*, std::string_view);
        };

        std::vector<Field> fields;

        bool readable;
        bool writable;
        unsigned mode_bitmask; // saved for FILEATTR

    public:
        FileDescriptor(Owner file, unsigned reclen, unsigned flags)
            : fd(fileno(file.get())), stream(std::move(file)),
              fpout(stream.get()), fpin(stream.get()), record_width(reclen),
              readable(flags & 1), writable(flags & 2), mode_bitmask(flags)
        {
        }

        unsigned Mode() const { return mode_bitmask >> 4; }

        void Seek(BAS_LNG position)
        {
            if(position < 1) B_ERROR(63);
            auto offset = static_cast<unsigned long long>(position-1)
                        * (Mode() == 2 ? record_width : 1);
            if(offset > std::numeric_limits<off_t>::max()) B_ERROR(63);
            if(fseeko(stream.get(), off_t(offset), SEEK_SET)) B_ERROR_Errno();
            direction = 0;
        }

        // C update streams require a positioning operation on direction changes.
        FILE* Prepare(bool writing, BAS_LNG position=-1)
        {
            if(writing ? !writable : !readable) B_ERROR(54);
            const int next = writing ? 1 : -1;
            if(position != -1) Seek(position);
            else if(direction && direction != next && fseeko(stream.get(), 0, SEEK_CUR))
                B_ERROR_Errno();
            direction = next;
            return stream.get();
        }

        template<bool writing>
        void Transfer(BAS_LNG position, std::conditional_t<writing, const void*, void*> data,
                      std::size_t n)
        {
            if(Mode() != 2 && Mode() != 5) B_ERROR(54);
            if(Mode() == 2 && n > record_width) B_ERROR(59);
            auto fp = Prepare(writing, position);
            if constexpr(writing)
            {
                if(n && std::fwrite(data, 1, n, fp) != n) B_ERROR_Errno();
            }
            else if(n && std::fread(data, 1, n, fp) != n)
            {
                if(std::ferror(fp)) B_ERROR_Errno();
                B_ERROR(62);
            }
            if(Mode() == 2 && n < record_width &&
               fseeko(fp, record_width-n, SEEK_CUR)) B_ERROR_Errno();
        }

    private:
        int direction = 0;
    };

    // fdmap is std::map rather than std::unordered_map,
    // because we need numeric ordering for FREEFILE to work.
    //
    std::map<int/*qbasic filenum*/, std::shared_ptr<FileDescriptor>> fdmap;

    inline FileDescriptor& B_File(int number)
    {
        auto i = fdmap.find(number);
        if(i == fdmap.end()) B_ERROR(52);
        return *i->second;
    }

    int B_CloseAll()
    {
        int error = 0;
        for(auto& f: fdmap)
            if(std::fclose(f.second->stream.release()) && !error) error = B_ERROR_TranslateErrno();
        fdmap.clear();
        return error;
    }
    #define QBC_HAS_FILES
