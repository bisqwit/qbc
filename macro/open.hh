#include <unistd.h>   // open,close
#include <fcntl.h>    // O_RDONLY
#include <sys/stat.h>
#include <sys/file.h> // flock

#include "macro/filedescriptor.hh"
#include "macro/error_from_errno.hh"
#include "macro/ucases.hh"

    void B_OPEN_Do(const char* filename, BAS_INT filenumber,  unsigned mode_bitmask, BAS_LNG reclen=0)
    B_TRACE_BEGIN
    {
        if(filenumber < 1 || filenumber > 255) B_ERROR(52);
        if(fdmap.find(filenumber) != fdmap.end()) B_ERROR(55); // file already open
        if(reclen < 0) B_ERROR(63); // bad record length

        unsigned mode    = mode_bitmask >> 4;

        if(mode > 5 || mode==4 || (mode_bitmask&3) == 0) B_ERROR(54); // bad file mode

        bool access_read  = mode_bitmask&1;
        bool access_write = mode_bitmask&2;
        bool lock_read    = mode_bitmask&4;
        bool lock_write   = mode_bitmask&8;

        // modes:
        //   0=INPUT
        //   1=OUTPUT
        //   2=RANDOM
        //   3=APPEND
        //   5=BINARY
        // these values are chosen for compatibility with FILEATTR.

        bool create   = access_write;
        bool append   = access_write && mode==3;

        unsigned open_flags = access_read ? access_write ? O_RDWR : O_RDONLY : O_WRONLY;
        if(create)    open_flags |= O_CREAT;
        if(append)    open_flags |= O_APPEND;

        if(reclen == 0) reclen = (mode==2 || mode==5) ? 128 : 512;
        if(mode == 5) reclen = 1; // For BINARY files, ignore the record length

        /* Note: CONS: should return GET_STDOUT()
         * SCRN: and KYBD: should return cons instead
         * LPT1: and LPT1:BIN should return GET_PRINTER()
         */
        // Device names are not filesystem paths. Until the stream table
        // supports them, never create or truncate a similarly named file.
        const auto device = B_FuncUCASE_S(filename);
        if(device=="CONS:" || device=="CON:" || device=="SCRN:" || device=="KYBD:"
           || device=="LPT1:" || device=="LPT1:BIN") B_ERROR(73);

        int fd = open(filename, open_flags, 0644);
        if(fd < 0) B_ERROR_Errno();

        const char* how = access_read ? (access_write ? "r+" : "r") : "w";
        FileDescriptor::Owner file(fdopen(fd, how));
        if(!file)
        {
            int error = B_ERROR_TranslateErrno();
            close(fd);
            B_ERROR(error);
        }

        const bool lock = lock_write || lock_read;
        if(flock(fd, lock ? LOCK_EX : LOCK_SH) < 0 && lock) B_ERROR_Errno();
        // ACCESS WRITE alone never implies replacement. Lock before truncating.
        if(mode == 1)
        {
            struct stat st;
            if(fstat(fd, &st) < 0) B_ERROR_Errno();
            if(S_ISREG(st.st_mode) && ftruncate(fd, 0) < 0) B_ERROR_Errno();
        }
        if(append && fseeko(file.get(), 0, SEEK_END) && errno != ESPIPE) B_ERROR_Errno();
        fdmap.emplace(filenumber, std::make_shared<FileDescriptor>(std::move(file), reclen, mode_bitmask));
    }
    B_TRACE_END(filename,filenumber,mode_bitmask,reclen)

    template<typename TS, typename...T>
    void B_OPEN(TS&& filename, T&&... rest)
        requires std::convertible_to<std::decay_t<TS>, std::string_view>
    {
        if constexpr(std::is_same_v<std::decay_t<TS>, std::string>)
            B_OPEN_Do(filename.c_str(), std::forward<T>(rest)...);
        else if constexpr(std::is_same_v<std::decay_t<TS>, std::string_view>)
            B_OPEN_Do(std::string(filename).c_str(), std::forward<T>(rest)...);
        else
            B_OPEN_Do(filename, std::forward<T>(rest)...);
    }
